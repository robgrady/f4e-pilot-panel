# F-4E pilot panel for DCS

[**Open the P05 configurator**](https://robgrady.github.io/f4e-pilot-panel/) · [Download the trial kit](https://robgrady.github.io/f4e-pilot-panel/P05-Trial.zip) · [All print files](https://robgrady.github.io/f4e-pilot-panel/P05-Print.zip) · [Excel BOM](https://robgrady.github.io/f4e-pilot-panel/P05/P05%20No-solder%20BOM.xlsx) · [Build guide](https://robgrady.github.io/f4e-pilot-panel/P05/Build%20guide.pdf)

## P05 · No-solder prototype

Five printed detent mechanisms provide 45 selector positions. Six illuminated station keys, the two push centers and the indicator lamps connect to a USB-powered Arduino Mega. The printed case has an electronics tray and an adjustable MONSTERTECH plate.

1. **Start with the [trial kit](https://robgrady.github.io/f4e-pilot-panel/P05-Trial.zip).** Plate 01 checks fit. Plates 01B–01D in First build add the sockets, station key and DELIVERY mechanism. Plan on about 45 g of PETG before waste. Test the spring contacts with power disconnected, especially the toggle blade in socket S. This build involves cutting spring steel, stripping wire, tapping and bonding.
2. **Choose your printer and rail orientation.** The [H2C or dual-printer setup](https://robgrady.github.io/f4e-pilot-panel/#p05=1&printer=Both&view=Front&tab=Plates) uses one carrier on 08. The [U1 setup](https://robgrady.github.io/f4e-pilot-panel/#p05=1&printer=U1&view=Front&tab=Plates) uses 09 and 10 with four splices. Both share 01–07 and 11–16. The grouped 3MFs and individual STLs are alternatives. Use the guide for 0.20 mm settings.
3. **Set your budget.** Estimated materials are $176.67 with the single carrier or $182.43 with the split carrier. Tools, taxes and shipping are separate. Adjust prices and stock in the configurator and download your selected build. The [default CSV](P05/P05%20BOM.csv) and [Excel workbook](P05/P05%20No-solder%20BOM.xlsx) compare both options.
4. **Keep P05 hardware, [wiring and firmware](P05/Electrical/) together.** Leave simulator inputs disabled until calibration and DCS-BIOS mapping checks pass. The P04 shop harness, lamp board and external power supply are incompatible with P05.

[Full offline P05 workshop](https://robgrady.github.io/f4e-pilot-panel/P05-Workshop.zip) · [P05 files in GitHub](P05/) · [Verification and remaining bench checks](P05/Verification.txt)

Extract the complete archive and open `F-4E Configurator.html`. The **Feedback** button creates a draft with a link to your current setup. Prices and inventory stay out of that link. Printed fit, spring retention, rail strength and operation in DCS still need physical or live testing.

## P04 · Shop-assembled workshop

[Open the interactive 3D panel](https://robgrady.github.io/f4e-pilot-panel/Panel%20viewer.html) · [Explore the LED driver](https://robgrady.github.io/f4e-pilot-panel/Driver%20viewer.html) · [Downloads](https://robgrady.github.io/f4e-pilot-panel/Downloads.html)

**09 Value 2925 · 70 mm shell · adjustable Rail 80 mount**

This DCS home cockpit prototype combines a printed pilot control panel with an Arduino Mega 2560 and a removable electronics tray. An assembly shop supplies the wired front and tray. The builder mates 12 labeled plugs and mounts the panel without soldering or crimping at home.

[![Exploded view of the F-4E pilot controls, enclosure, electronics and rail mount](Workshop/Panel%20overview.png)](https://robgrady.github.io/f4e-pilot-panel/Panel%20viewer.html)

### P04 feedback

Choose **Give feedback** in any of the four viewers or the downloads page. Use **Copy view link** to share the selected part, wire or connector. The link leaves out your note, search text, local path and checkmarks. You can copy the full draft, review it in your email app, or continue to a public GitHub issue. Posting and sending are separate actions. GitHub issues require sign-in.

### Start the P04 build

1. In the [panel viewer](https://robgrady.github.io/f4e-pilot-panel/Panel%20viewer.html), try **Inside**. Open **Wiring**, search for `J09.01`, then use **Through** to follow the green station lamp lead.
2. In the [driver viewer](https://robgrady.github.io/f4e-pilot-panel/Driver%20viewer.html), choose **12 plugs**, then **J09**. Cavity 01 connects the driver to the first lamp cathode.
3. Read the [plug-in guide](Workshop/Start%20here.pdf) before ordering. The [budget workbook](Workshop/Plug-in%20budget.xlsx) separates personal purchases, shop materials and an optional four-breadboard USB exercise. Assembly labor needs a quote.
4. [Download the offline workshop](https://robgrady.github.io/f4e-pilot-panel/P04-Workshop.zip) and extract the entire folder. Open `Panel viewer.html` or `Driver viewer.html` locally. The [shop packet](https://robgrady.github.io/f4e-pilot-panel/P04-Shop.zip) excludes the budget workbook and independent bench sketch.

| Task | Files |
| --- | --- |
| Inspect the controls | [Station key](https://robgrady.github.io/f4e-pilot-panel/Reference/Button%20viewer.html) · [Push-center selectors](https://robgrady.github.io/f4e-pilot-panel/Reference/Selector%20viewer.html) |
| Fit and print | [STEP assemblies](Workshop/CAD/) · [Print files and 0.20 mm settings](Workshop/Print/) · [Quantity list](Workshop/Print/Print%20checklist.csv) |
| Request shop assembly | [Quote request](Workshop/Quote%20request.txt) · [Pad maps](Workshop/Pad%20maps.pdf) · [Current landing schedule](Workshop/Schedules/Shop%20card%20build.csv) |
| Commission the rig | [Full Mega firmware and acceptance log](Workshop/Rig%20firmware/) · [Optional USB-only test](Workshop/Bench/) |
| Review verification | [Driver checks](Workshop/Verification.txt) · [Panel checks](Workshop/Panel%20checks.txt) |

The original panel guide and subassembly tutorials remain as mechanical and shop references. Use the current plug-in guide and physical landing schedule for final wiring. Keep both positive 5 V rails separate. The USB breadboard test uses its own sketch and must stay disconnected from the panel and external lamp supply.

**Prototype status.** Digital geometry, slicing, electrical connectivity and simulated inputs have been checked. Printed fit, mounting loads, actual electrical behavior, pricing and live DCS mappings still require verification. For entertainment simulation only.

## Source and checks

The [P05 viewer source](Source/p05/) uses the schedules and printable parts in P05. The P04 source and editable STEP files remain in Source and Workshop. Use Node.js with npm to install the locked dependencies. The npm build regenerates the five standalone P04 pages. Run the checks from the repository root with Python 3.10+ and a C++17 compiler.

```sh
npm --prefix Source ci --ignore-scripts
npm --prefix Source run build
python3 Source/test/check.py
c++ -std=c++17 -ISource/test -IWorkshop/Bench/DriverCheck Source/test/qa.cpp -o /tmp/p04-check
/tmp/p04-check
python3 tools/site.py
```

The site builder expects a clean `dist` location. It bundles the P05 interface, checks print hashes, quantities, workbook totals, wire endpoints and links, then generates the P05 and P04 downloads and static site. GitHub Actions verifies the checked-in workshop and deploys it on pushes to main. Third-party library notices are embedded in the viewers.
