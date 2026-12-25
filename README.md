# F-4E pilot panel for DCS

[Open the interactive 3D panel](https://robgrady.github.io/f4e-pilot-panel/) · [Explore the LED driver](https://robgrady.github.io/f4e-pilot-panel/Driver%20viewer.html) · [Downloads](https://robgrady.github.io/f4e-pilot-panel/Downloads.html)

**P04 · 09 Value 2925 · 70 mm shell · adjustable Rail 80 mount**

This DCS home cockpit prototype combines a printed pilot control panel with an Arduino Mega 2560 and a removable electronics tray. An assembly shop supplies the wired front and tray. The builder mates 12 labeled plugs and mounts the panel without soldering or crimping at home.

[![Exploded view of the F-4E pilot controls, enclosure, electronics and rail mount](Workshop/Panel%20overview.png)](https://robgrady.github.io/f4e-pilot-panel/)

## Give feedback

Choose **Give feedback** in any of the four viewers or the downloads page. Use **Copy view link** to share the selected part, wire or connector. The link leaves out your note, search text, local path and checkmarks. You can copy the full draft, review it in your email app, or continue to a public GitHub issue. Posting and sending are separate actions. GitHub issues require sign-in.

## Start here

1. In the [panel viewer](https://robgrady.github.io/f4e-pilot-panel/), try **Inside**. Open **Wiring**, search for `J09.01`, then use **Through** to follow the green station lamp lead.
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

The [viewer source](Source/) includes the panel mesh, contact data and the interactive applications. The editable STEP assemblies and printable models are under Workshop. Use Node.js with npm to rebuild all five standalone HTML pages. Run the checks from the repository root with Python 3.10+ and a C++17 compiler.

```sh
npm --prefix Source ci --ignore-scripts
npm --prefix Source run build
python3 Source/test/check.py
c++ -std=c++17 -ISource/test -IWorkshop/Bench/DriverCheck Source/test/qa.cpp -o /tmp/p04-check
/tmp/p04-check
python3 tools/site.py
```

The site builder expects a clean `dist` location. It checks print hashes and file links, then generates the two ZIPs and the static Pages site. GitHub Actions verifies the checked-in workshop and deploys it on pushes to main. Third-party library notices are embedded in the viewers.
