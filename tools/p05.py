"""Publish P05 from one set of print files and schedules, separate from P04."""
import base64
from collections import Counter
import csv
from decimal import Decimal, ROUND_HALF_UP
import gzip
import hashlib
import io
import json
from pathlib import Path
import shutil
import subprocess
from xml.etree import ElementTree as ET
import zipfile

ROOT = Path(__file__).resolve().parents[1]
FILES = ROOT / 'P05'
SOURCE = ROOT / 'Source/p05'
PUBLIC = 'https://robgrady.github.io/f4e-pilot-panel/'
WORKBOOK = 'P05 No-solder BOM.xlsx'


def rows(name):
    with (FILES / name).open(encoding='utf-8-sig', newline='') as src:
        return list(csv.reader(src))[1:]


def check_order():
    data = rows('P05 BOM.csv')
    footer = data.pop()
    assert footer[0] == 'Materials'
    totals = Counter()
    items = []
    for group, part, unit, qty, u1, price, hcost, ucost, basis, supplier, url, note in data:
        for idx, (amount, cost) in enumerate(((qty, hcost), (u1, ucost))):
            expected = (int(amount) * Decimal(price)).quantize(Decimal('.01'), rounding=ROUND_HALF_UP)
            assert expected == Decimal(cost), part
            totals[group == 'Tool', idx] += expected
        assert not url or url.startswith('https://'), part
        items.append(dict(group=group, part=part, unit=unit, qty=int(qty), u1=int(u1),
                          price=float(price), basis=basis, source=supplier, url=url, note=note))
    with zipfile.ZipFile(FILES / WORKBOOK) as book:
        assert book.testzip() is None
        worksheet = ET.fromstring(book.read('xl/worksheets/sheet1.xml'))
        assert not worksheet.findall('.//{*}c[@t="e"]')
        for idx, col in enumerate('IJ'):
            assert totals[False, idx] == Decimal(footer[idx + 6])
            for line in (5, 6):
                cached = worksheet.find(f'.//{{*}}c[@r="{col}{line}"]/{{*}}v').text
                assert abs(Decimal(cached) - totals[line == 6, idx]) < Decimal('.001')
        links = [node.text for node in worksheet.findall('.//{*}f') if node.text.startswith('HYPERLINK(')]
        for item in items:
            if item['url']:
                assert any(item['url'] in link for link in links), item['part']
    print('P05 materials (H2C / U1)', totals[False, 0], totals[False, 1])
    return items


def check_parts():
    checks = {}
    for folder, expected in [('Print', 56), ('Plates', 16), ('First build', 3)]:
        checked = checks[folder] = rows(folder + '/Slice checks.csv')
        assert len(checked) == expected
        for group, name, _, layer, *rest in checked:
            model = FILES / folder / group / name
            assert float(layer) == .20 and int(rest[3]) > 0, model
            assert hashlib.sha256(model.read_bytes()).hexdigest() == rest[-1], model
    parts = rows('Print/Quantities.csv')
    plates = rows('Plates/Plate list.csv')
    assert [p[:2] for p in plates] == [p[:2] for p in checks['Plates']]
    assert [p[:3] for p in parts] == [p[:3] for p in checks['Print']]
    for part, check in zip(parts, checks['Print']):
        part.extend([float(check[9]), int(check[7])])
    for skip in ('U1', 'H2C'):
        needed = Counter({Path(r[1]).stem: int(r[2]) for r in parts if r[0] != skip})
        included = Counter()
        for plate in plates:
            if plate[0] == skip:
                continue
            for component in plate[-1].split(' / '):
                count, name = component.split(' × ')
                included[name] += int(count)
        assert included == needed, (needed - included, included - needed)
    return parts, plates


def archive(files):
    """Keep member timestamps stable so the asset URL changes only with its content."""
    buffer = io.BytesIO()
    with zipfile.ZipFile(buffer, 'w') as package:
        for name, data in sorted(files.items()):
            package.writestr(zipfile.ZipInfo(name), data, compress_type=zipfile.ZIP_DEFLATED, compresslevel=5)
    with zipfile.ZipFile(buffer) as check:
        assert check.testzip() is None and len(check.namelist()) == len(files)
    return buffer.getvalue()


def publish(out):
    parts, plates = check_parts()
    wires = rows('Electrical/Wires.csv')
    lamps = rows('Electrical/Lamp rows.csv')
    trial = rows('First build/Trial wires.csv')
    assert len(wires) == 125 and len({p for row in wires for p in row[3:5]}) == 250
    assert len(trial) == len({row[0] for row in trial}) == 43 and all(row in wires for row in trial)
    trial_parts = rows('First build/Trial parts.csv')
    parts_by_name = {r[1]: r for r in rows('P05 BOM.csv')}
    for _, _, name, _, supplier, url in trial_parts:
        assert parts_by_name[name][9:11] == [supplier, url], name
    assert len(trial_parts) == len({r[2] for r in trial_parts}) == 24
    settings = {r[1]: r[3:7] for folder in ('Plates', 'First build')
                for r in rows(folder + '/Slice checks.csv')}
    assert len(settings) == 19
    assert len(lamps) == 21
    for _, _, _, _, ohms, terminal, name, pin in lamps:
        assert ohms == '2200 ohm'
        assert [terminal, name + ' long leg'] in [r[3:5] for r in wires]
        assert [name + ' short leg', 'Mega ' + pin] in [r[3:5] for r in wires]

    files = {}
    for file in sorted(FILES.rglob('*')):
        path = file.relative_to(FILES)
        if any(p.startswith('.') or p == '__pycache__' for p in path.parts) or not file.is_file():
            continue
        assert file.suffix in {'.csv', '.xlsx', '.pdf', '.svg', '.stl', '.3mf', '.txt', '.py', '.ino', '.h'}
        dest = out / 'P05' / path
        dest.parent.mkdir(exist_ok=True, parents=True)
        shutil.copyfile(file, dest)
        files[path.as_posix()] = file.read_bytes()

    inlays = [name for name in files if name.startswith('Optional inlays/')]
    with zipfile.ZipFile(SOURCE / 'ink.zip') as legends:
        ink = {key: legends.read(key) for key in legends.namelist()}
    assert len(inlays) == 14
    assert set(ink) == {'_ink/' + Path(name).stem + '.stl' for name in inlays}
    scene = json.loads((SOURCE / 'scene.json').read_text())
    assert all(row[0] + '.stl' in {p[1] for p in parts} for row in scene)
    data = dict(rows=check_order(), wires=wires, led=lamps, parts=parts, plates=plates,
                inlays=inlays, scene=scene, settings=settings, trialParts=trial_parts,
                trial=[r[0] for r in trial],
                trialPlates=[k for k in files if k.startswith('First build/') and k.endswith('.3mf')])
    payload = archive(files | ink)
    asset = 'p05-' + hashlib.sha256(payload).hexdigest()[:14] + '.zip'
    (out / asset).write_bytes(payload)
    code = subprocess.check_output(['node', 'build.cjs'], cwd=SOURCE, text=True)
    template = (SOURCE / 'ui.html').read_text().replace('WORKSHOP_CSS', (SOURCE / 'workshop.css').read_text())
    credits = (SOURCE / 'contributors.html').read_text()
    for name in ('front', 'exploded'):
        image = base64.b64encode((SOURCE / (name + '.webp')).read_bytes()).decode()
        template = template.replace(name.upper() + '_PREVIEW', image)
        credits = credits.replace(f'src="{name}.webp"', f'src="data:image/webp;base64,{image}"')
    notice = '\n'.join(files['Licenses/' + f].decode() for f in ['Three.txt', 'fflate.txt'])
    template = template.replace('</head>', '<!-- ' + notice + ' --></head>')
    template = template.replace('>DATA</script>', '>' + json.dumps(data).replace('<', r'\u003c') + '</script>')

    # The original P04 workshop shared view links at the site root with #v=1.
    redirect = """<script>if(new URLSearchParams(location.hash.slice(1)).get('v')==='1'){
        location.replace('Panel%20viewer.html'+location.hash)
    }</script>"""
    live = template.replace('<!--P04_HASH-->', redirect).replace('ASSET_URL', asset).replace('>BINARY<', '><')
    live = live.replace('>CODE</script>', '>' + code + '</script>')
    (out / 'index.html').write_text(live)
    (out / 'F-4E Configurator.html').write_text(live)
    (out / 'contributors.html').write_text(credits)

    offline = template.replace('ASSET_URL', '').replace('>BINARY<', '>' + base64.b64encode(payload).decode() + '<')
    for filename in ('Panel viewer.html', 'Downloads.html', 'P05-Print.zip', 'P05-Workshop.zip'):
        offline = offline.replace('href="' + filename + '"', 'href="' + PUBLIC + filename + '"')
    offline = offline.replace('href="P05/', 'href="').replace('>CODE</script>', '>' + code + '</script>')
    previous = gzip.decompress((SOURCE / 'previous.html.gz').read_bytes())
    assert previous.count(b'__P04_ARCHIVE__') == 1
    previous = previous.replace(b'__P04_ARCHIVE__', gzip.decompress((SOURCE / 'previous-parts.json.gz').read_bytes()))
    (out / 'Previous builds.html').write_bytes(previous)

    trial_files = {k: v for k, v in files.items() if k.startswith(('First build/', 'Plates/Trial/',
                   'Electrical/', 'Artwork/')) or k in ('Build guide.pdf', 'P05 BOM.csv', WORKBOOK)}
    trial_files['START HERE.txt'] = trial_files['First build/Print sequence.txt']
    assert {Path(k).name.split()[0] for k in trial_files if k.endswith('.3mf')} == {'01', '01B', '01C', '01D'}
    (out / 'P05-Trial.zip').write_bytes(archive(trial_files))
    printing = {k: v for k, v in files.items() if k.startswith(('Print/', 'Plates/', 'Artwork/',
                'First build/', 'Optional inlays/')) or k in ('Build guide.pdf', 'Verification.txt')}
    (out / 'P05-Print.zip').write_bytes(archive(printing))
    workshop = files | {'Previous builds.html': previous, 'F-4E Configurator.html': offline.encode(),
                        'contributors.html': credits.replace('href="index.html', 'href="F-4E Configurator.html').encode()}
    (out / 'P05-Workshop.zip').write_bytes(archive({'P05/' + k: v for k, v in workshop.items()}))
    print('P05 ZIP files verified. Trial, print and workshop member counts:',
          len(trial_files), len(printing), len(workshop))
