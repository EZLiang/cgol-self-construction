# gSoD by Hippo.69
Repository: [https://github.com/Hippo-69/CGoL_gSoD](https://github.com/Hippo-69/CGoL_gSoD)

This is a GoL_destroy like program, but searches for a destruction with seeds and one trigger glider from a given direction. Currently it seems like it requires the input glider to be able to reach the pattern while staying inside the envelope.

Command-line usage: `gSoD <pattern file> <beamwidth> <parallelism> <options>`

Options: each option argument has the name `option_name=option_value`. Available options and their default values:
 - `moga=200`: maximum output gliders allowed
 - `meg=1024`: maximum extra generations
 - `mb=2048`: maximum branching
 - `mub=40`: maximum used branching
 - `mota=10`: maximum object types allowed
 - `p=70`: pessimism
 - `rc=1200`: restart cost
 - `bf=0`: blinkers forbidden (0 or 1)
 - `og=0`: output gliders allowed (0 or 1)

## Setup
To download just `git clone https://github.com/Hippo-69/CGoL_gSoD`, and to compile, `cd CGoL_gSoD` and run `make`. If you try to run gSoD then it will usually complain about "not a directory" so to prevent this, make sure that your input file is always in the same directory as a directory named `gSoD`. That directory is where the temporary files go. So for example, I might have this directory structure:
```
gSoD
  ├ <input files>
  ├ gSoD
  │   └ <temporary files>
  └ CGoL_gSoD
      ├ gSoD executable
      └ <other files>
```

Note that the output will appear in the temporary files directory as `gSoD/<input name>/SoD_best_clean.mc`.

## Input file format
The input files are provided in LifeHistory14. This uses various states to mark functions:
 - State 1: pattern to destroy
 - State 5: input glider
 - State 254: envelope of pattern

Unlike GoL_destroy, gSoD will automatically calculate a reasonable space to place seeds to avoid the envelope and a reasonable reaction envelope. So there is no direct analogue of state 2 or 4 in gSoD. You can set up the search by just running the pattern in LifeHistory14 to get the state 1 and state 254 parts and add the input glider.

Sample input file:
```
x = 230, y = 208, rule = LifeHistory14
229.yN$228.EyN$227.E2yN$226.yN3E$225.4yN$224.4yN$223.4yN$222.4yN$221.
4yN$220.4yN$219.4yN$218.4yN$217.4yN$216.4yN$215.4yN$214.4yN$213.4yN$
212.4yN$211.4yN$210.4yN$209.4yN$208.4yN$207.4yN$206.4yN$205.4yN$204.
4yN$203.4yN$202.4yN$201.4yN$200.4yN$199.4yN$82.2A114.4yN$81.A.A113.4yN
$75.2A4.A114.4yN$73.A2.A2.2A.4A109.4yN$73.2A.A.A.A.A2.A108.4yN$76.A.A
yNAyNAyN109.4yN$76.A.AyN2AyN109.4yN$77.AyN.2yN109.4yN$80.3yN107.4yN$
80.4yN6.2A97.4yN$78.3yN2AyN6.A97.4yN$78.3yN2AyN3.yNA.A96.4yN$76.10yN.
yN2A96.4yN$75.13yN97.4yN$74.14yN96.4yN$73.15yN95.4yN$72.4yN2.8yN96.4yN
$71.4yN5.6yN95.4yN$70.4yN4.9yN93.4yN$69.4yN5.2A4.4yN91.4yN$68.4yN7.A
5.4yN89.4yN$67.4yN5.3A7.4yN87.4yN$66.4yN6.A10.4yN85.4yN$65.4yN19.4yN
83.4yN$64.4yN21.4yN81.4yN$63.4yN23.4yN79.4yN$62.4yN25.4yN77.4yN$61.4yN
27.4yN75.4yN$60.4yN29.4yN73.4yN$59.4yN31.4yN71.4yN$58.4yN33.4yN69.4yN
$52.yN4.4yN35.4yN67.4yN$50.4yN2.4yN37.4yN65.4yN$49.10yN39.4yN63.4yN$
48.2yN2A6yN.3yN37.4yN61.4yN$47.2yNA2yNA10yN37.4yN59.4yN$46.4yN2A9yNA
2yN37.4yN12.A44.4yN$yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN
.yN.yN.yN.yN.yN.16yNAyNA39.4yN3.yN5.3A8.A34.4yN$61yN2A40.8yN3.A9.3A
15.A17.4yN6.2A3.2A$62yN42.7yN3.2A7.A18.3A14.4yN6.yN2AyN.yN2AyN$60yN
45.11yN3.yN3.2A20.A12.4yN4.yN3.3yN2.2yN$61yN45.8yN3.8yN19.2A11.4yN3.
4yN.3yN.3yN$61yN46.16yN21.yN11.13yN.7yN5.2A$.yN.yN.yN.yN.yN.yN.yN.yN.
yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.16yN46.16yN19.3yN9.23yN5.A$
47.14yN44.19yN16.6yN4.8yN.19yN.yNA.A$47.13yN45.21yN11.10yN2.29yN.yN2A
$47.11yN39.32yN2.2yN3.44yN$46.13yN37.45yN2A37yN$45.15yN35.14yNA8yN.
22yN2A37yN$44.16yN36.12yNAyNA4yN.yN2.60yN$43.17yN36.12yNA2yNA7.58yN$
44.16yN31.2A.15yN2AyN8.59yN$45.13yN33.A.A18yN15.4yN.13yN4.25yN3.2A$
45.5yN2A2yN38.AyN.14yN2.yN2A14.3yN5.yN.7yN4.yN4.20yN3.A$47.3yN2A2yN
41.8yN2.4yN2.yNA.A14.4yN15.2A7.15yN6.3A$47.8yN40.8yN4.yN6.A16.2A15.A
12.11yN8.A$46.8yN40.7yN13.2A15.A17.3A8.13yN$46.8yN17.A23.6yN31.3A16.A
7.15yN$46.7yN16.3A19.10yN33.A23.16yN$46.7yN15.A21.11yN56.17yN$47.6yN
15.2A20.11yN.2yN54.16yN$47.6yN13.4yN19.14yN2A54.13yN$48.5yN12.3yN5.yN
.7yN7.12yN.yN2A54.5yN2A2yN.3yN$48.6yN10.4yN.13yN4.yN2.13yN.yN57.3yN2A
2yN2.4yN$47.6yN4.45yN59.8yN3.2A$47.7yN2.45yN59.8yN4.A$48.6yN2.45yN59.
8yN5.3A$48.7yN.22yN2A21yN59.7yN8.A$47.31yN2A22yN2.yN55.7yN$47.19yN2.
2yN3.11yN2.2yN3.7yN2A2yN.yN2A55.6yN7.A$46.17yN11.10yN8.yN.3yNA2yNA3yN
2A55.6yN6.A.A$42.yN3.15yN16.6yN13.2yN2A2yN.2yN57.5yN6.A.A$41.2AyN.15yN
19.3yN14.6yN60.6yN4.2A.3A$41.2A18yN20.yN15.4yN60.6yN6.yN4.A$42.yN.3yN
2A12yN20.2A14.4yN60.7yN3.yN2AyN3A$45.2yN2A11yN22.A15.2yN62.8yN.yN2A.A
$46.2yN2.10yN19.3A80.10yN$45.2yN3.6yN.yN21.A81.3yN2A6yN$44.yN2AyN2.4yN
101.2A5.2yN2A6yN$45.2A3.2yN2AyN101.A5.10yN$52.2A102.A.AyN2.11yN$157.
2AyN.12yN$159.15yN$159.16yN$159.16yN.2yN$159.18yN2A$158.17yN.yN2A$
157.4yN2.8yN.4yN.yN$156.4yN4.7yN$155.4yN5.6yN$154.4yN6.4yN$153.4yN5.A
3yN$152.4yN5.A.AyN$151.4yN6.A.A$150.4yN8.A$149.4yN6.3A$148.4yN7.A$
147.4yN$146.4yN$145.4yN$144.4yN$143.4yN$142.4yN$141.4yN$140.4yN$139.
4yN$138.4yN$137.4yN$136.4yN$135.4yN$134.4yN$133.4yN$132.4yN$131.4yN$
130.4yN$129.4yN$128.4yN$127.4yN$126.4yN$125.4yN$124.4yN$123.4yN$122.
4yN$109.2A10.4yN$110.A9.4yN$108.A10.4yN$108.5A5.4yN5.2A$113.A4.4yN5.A
$110.3AyN2.7yN.yNA.A$109.A.2yN3.7yN.yN2A$109.4A12yN$107.2A2.yNA3yN2A
7yN$106.A2.3AyN.2yN2A7yN$106.2A.A.yN3.10yN$109.A8.8yN$109.2A7.9yN$
119.3yN2.4yN$117.5yN3.4yN$117.2A7.4yN$118.A8.4yN$115.3A10.4yN$115.A
13.4yN$130.4yN$131.4yN$132.4yN$133.4yN$134.4yN$135.4yN$136.4yN$137.4yN
$138.4yN$139.4yN$140.4yN$141.4yN$142.4yN$143.4yN$144.4yN$145.4yN$146.
4yN$147.4yN$148.4yN$149.4yN$150.4yN$151.4yN$152.4yN$82.yN.yN.yN.yN.yN
.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN
.yN.yN.yN.yN.yN.yN.yN.5yN$80.yN.77yN$82.78yN.yN$80.81yN2A$81.80yN2A$
81.78yN2.yN$83.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.
yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN.yN2.2yN$157.yN
2A$158.A.A$156.A.A.3A$156.2A5.A$162.2A!
```
