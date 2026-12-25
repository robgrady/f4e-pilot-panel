# F-4E pilot panel for DCS

[**Open the P05 workshop**](https://robgrady.github.io/f4e-pilot-panel/) · [Download the trial kit](https://robgrady.github.io/f4e-pilot-panel/P05-Trial.zip) · [All print files](https://robgrady.github.io/f4e-pilot-panel/P05-Print.zip) · [Excel BOM](https://robgrady.github.io/f4e-pilot-panel/P05/P05%20No-solder%20BOM.xlsx) · [Build guide](https://robgrady.github.io/f4e-pilot-panel/P05/Build%20guide.pdf)

## P05 · No-solder prototype

Five printed detent mechanisms provide 45 selector positions. Six illuminated station keys, the two push centers and the indicator lamps connect to a USB-powered Arduino Mega. The printed case has an electronics tray and an adjustable MONSTERTECH plate.

Open **Build** beside the exploded 3D view. Select **[What to buy](https://robgrady.github.io/f4e-pilot-panel/#p05=1&tab=Parts&trial=1)** for the trial checklist and supplier links. Use **[Print files](https://robgrady.github.io/f4e-pilot-panel/#p05=1&tab=Plates&trial=1)** for the four plates with their slicer settings. Select **Start building** to follow the fit checks. Each of the 11 steps has a model view. Use **Return to kit** to restore your angle. **Wiring** lets you check off just the trial connections first. Your checks, last step, printer, rail and control choices stay in this browser when local storage is available.

1. **Start with the [trial kit](https://robgrady.github.io/f4e-pilot-panel/P05-Trial.zip).** Open START HERE.txt and [Trial parts.csv](P05/First%20build/Trial%20parts.csv). Use 01 and 01B to check fit, 01D for key lenses, then 01C for the selector grip. Confirm the key, lights and all 13 clicks before buying the rest. Plan on about 45 g of PETG before waste. Test the spring contacts with power disconnected, especially the toggle blade in socket S. This build involves cutting spring steel, stripping wire, tapping and bonding.
2. **Choose your printer and rail orientation.** The [H2C or dual-printer setup](https://robgrady.github.io/f4e-pilot-panel/#p05=1&printer=Both&view=Front&tab=Plates) uses one carrier on 08. The [U1 setup](https://robgrady.github.io/f4e-pilot-panel/#p05=1&printer=U1&view=Front&tab=Plates) uses 09 and 10 with four splices. Both share 01–07 and 11–16. The grouped 3MFs and individual STLs are alternatives. Use the guide for 0.20 mm settings.
3. **Check the BOM.** Estimated materials are $176.67 with the single carrier or $182.43 with the split carrier. Tools, taxes and shipping are separate. Adjust prices and stock in the configurator and download your selected build. The [default CSV](P05/P05%20BOM.csv) and [Excel workbook](P05/P05%20No-solder%20BOM.xlsx) compare both options.
4. **Keep P05 hardware, [wiring and firmware](P05/Electrical/) together.** Leave simulator inputs disabled until calibration and DCS-BIOS mapping checks pass. The P04 shop harness, lamp board and external power supply are incompatible with P05.

### [Optional buttons and switches](https://robgrady.github.io/f4e-pilot-panel/#p05=1&options=1)

Start with the standard parts or select either change independently. The printed parts, mechanical detents, LEDs and wiring are common to both options. Prices are estimates for the full set of each control.

| Control | Standard | Gold contacts | Added cost | Trial check |
| --- | --- | --- | ---: | --- |
| Six keys and two push centers | 10 × Omron B3F-1000 | 10 × [B3F-1002-G](https://www.digikey.com/en/products/detail/aratas-formerly-omron-components/B3F-1002-G/664748) | $23.56 | [The force rises from 0.98 to 1.76 N per switch](https://components.omron.com/us-en/datasheet_pdf/A070-E1.pdf). Test K3 and both T switches beneath the cap. |
| Four toggles | 3 × Tayda A-4567 and 1 × A-5108 | 3 × [C&K 7101SYZBE](https://www.digikey.com/en/products/detail/c-k/7101SYZBE/13113) and 1 × [7103SYZBE](https://www.digikey.com/en/products/detail/c-k/7103SYZBE/6802) | $47.42 | Check the [bushing and lug dimensions](https://edg.uchicago.edu/~bogdan/cratesum/doc/parts/7000series.pdf), fit in S, and the center-off position on the radar toggle. |

Test a sample with USB disconnected before ordering a set. Gold applies to the internal switch contacts. It does not establish spring clip retention or a longer service life. Choose **What to buy → Full panel → My BOM · CSV** for your selections or **Download selected build** for the files, hardware notes and CSV together. The Excel workbook and default CSV keep the standard parts.

[Full offline P05 workshop](https://robgrady.github.io/f4e-pilot-panel/P05-Workshop.zip) · [P05 files in GitHub](P05/) · [Verification and remaining bench checks](P05/Verification.txt)

Extract the complete archive and open `F-4E Configurator.html`. The **Feedback** button creates a draft with a link to your current setup. Prices and inventory stay out of that link. Printed fit, spring retention, rail strength and operation in DCS still need physical or live testing.

## [Contributors](https://robgrady.github.io/f4e-pilot-panel/contributors.html)

- Des
- Brian Aulbaugh
- Rob Grady

Spotted a mistake or found a way to make the build easier? [Send us your feedback](https://robgrady.github.io/f4e-pilot-panel/#feedback) to help the next builder. To join this list, include the name you’d like us to publish.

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
