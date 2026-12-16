# Implementation and evidence notes

## Provenance

The C++ source is transcribed from pages 2–5 of the supplied Communication Technologies Experiment 4 record. Line wrapping and whitespace were normalized and the missing final closing brace of `main()` was restored. No scheduling logic was changed. The source was not compiled or executed here; ns-3 is not installed in this environment.

The CSV contains the four rows from the recorded table (page 6) and matching terminal evidence (page 8). The two comparison charts were generated from this CSV, not from a new simulation. The page 8 terminal screenshot is the primary evidence. Earlier exploratory terminal screenshots used different scenario settings and are not included.

The GUI reference image is extracted from page 8. It is a presentation/reference image only: no runnable GUI source was supplied, and its packet counts and second-slot label differ from the C++ code and terminal results. Do not use the GUI image as quantitative evidence. The CSV and terminal screenshot are the authoritative record of the reported results.

## Run the C++ program

Use a compatible ns-3 release with Wi-Fi, internet, mobility, applications and FlowMonitor modules. Copy `src/d2d-interference.cc` into the `scratch/` directory of an existing ns-3 installation, then run from the ns-3 root:

```bash
./ns3 run "scratch/d2d-interference --management=0"
./ns3 run "scratch/d2d-interference --management=1"
```

## Interpretation

- This is IEEE 802.11g ad hoc networking, not LTE or NR sidelink. The time slots are imposed by application start/stop times, not a new MAC scheduler.
- The scheduled scenario has shorter active intervals and fewer transmitted packets, so the comparison is not equal offered traffic load.
- Throughput uses each flow's first-transmit to last-receive interval, not a common full-simulation denominator; do not infer aggregate capacity gains.
- The reported FlowMonitor `lostPackets` field is zero in all four rows, but some Tx and Rx counts differ. Do not claim zero packet loss or 100% delivery for both pairs. Unreceived packets may not have been classified as lost by the end of the simulation.
- The nominal application data rate is 2 Mbps; the code leaves the OnOff application's default OnTime and OffTime settings unchanged. Reproduction should document the ns-3 version and defaults.

The original college PDF is excluded to avoid exposing the student ID.
