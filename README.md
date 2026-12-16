# Interference Management for D2D-Style Ad Hoc Communication Using Time-Slot Scheduling

## Project Overview

This project investigates interference management in Device-to-Device (D2D)-style wireless communication using the ns-3 network simulator and C++.

Two transmitter–receiver pairs operating over a shared IEEE 802.11g ad hoc wireless channel are simulated to analyse the impact of simultaneous transmission and time-slot scheduling on network performance.

The simulation evaluates throughput, packet loss and mean delay using the ns-3 FlowMonitor module.

## Objectives

- Simulate D2D-style wireless communication using ns-3.
- Investigate shared-channel interference between multiple wireless links.
- Implement time-slot-based transmission scheduling.
- Compare simultaneous and scheduled transmission scenarios.
- Evaluate throughput, packet loss and mean delay.
- Analyse wireless resource allocation and network performance.

## Technologies Used

- ns-3 Network Simulator
- C++
- CMake
- Ubuntu Linux / WSL
- IEEE 802.11g
- UDP/IP
- ns-3 FlowMonitor
- Wireless Propagation Modelling

## System Architecture

The simulation consists of four wireless nodes forming two independent transmitter–receiver pairs.

- Pair 1: Transmitter 1 and Receiver 1
- Pair 2: Transmitter 2 and Receiver 2

Both pairs operate over a shared wireless channel using an IEEE 802.11g ad hoc MAC configuration.

The log-distance propagation loss model is used to represent wireless signal attenuation.

## Simulation Parameters

| Parameter | Value |
|---|---|
| Network Simulator | ns-3 |
| Number of Wireless Nodes | 4 |
| Communication Pairs | 2 |
| Wireless Standard | IEEE 802.11g |
| MAC Configuration | Ad Hoc |
| PHY Data Rate | 6 Mbps |
| Transport Protocol | UDP |
| Configured Application Data Rate | 2 Mbps per pair |
| Packet Size | 512 bytes |
| Transmission Power | 16 dBm |
| Propagation Model | Log-Distance |
| Path Loss Exponent | 3.0 |
| Simulation Duration | 10 seconds |
| Transmitter–Receiver Distance | 5 m |

## Simulation Scenarios

### Scenario 1: Without Interference Management

Both transmitter–receiver pairs transmit simultaneously over the shared wireless channel.

- Pair 1 transmission: 1–9 seconds
- Pair 2 transmission: 1–9 seconds

Simultaneous transmissions introduce shared-channel contention and potential interference, affecting network performance.

### Scenario 2: Time-Slot-Based Interference Management

The two communication pairs are assigned separate transmission intervals.

- Pair 1 transmission: 1–5 seconds
- Pair 2 transmission: 5.1–9 seconds

This scheduling strategy reduces overlapping transmissions and enables evaluation of its impact on communication latency.

## Performance Metrics

### Throughput

Throughput represents the successfully received data per unit time over the measured flow interval.

### Mean Delay

Mean Delay = Total Packet Delay / Number of Received Packets

Mean delay represents the average end-to-end latency experienced by successfully received packets.

### Packet Loss

Packet loss statistics are collected using FlowMonitor to evaluate packet delivery performance.

## Simulation Results

| Scenario | Pair | Throughput (Mbps) | Mean Delay (ms) |
|---|---|---:|---:|
| Simultaneous Transmission | Pair 1 | 1.201 | 14.230 |
| Simultaneous Transmission | Pair 2 | 1.200 | 23.202 |
| Time-Slot Scheduling | Pair 1 | 1.407 | 0.859 |
| Time-Slot Scheduling | Pair 2 | 1.381 | 0.878 |

## Performance Analysis

| Performance Metric | Pair 1 | Pair 2 |
|---|---:|---:|
| Mean Delay Reduction | 93.96% | 96.22% |
| Measured Throughput Improvement | 17.15% | 15.08% |

Under the selected simulation conditions, time-slot scheduling significantly reduced mean packet delay by separating the transmission periods of the two wireless communication pairs.

## Implementation Workflow

1. Create four wireless nodes.
2. Configure node positions and propagation parameters.
3. Install IEEE 802.11g PHY and ad hoc MAC layers.
4. Configure IPv4 addressing and UDP applications.
5. Simulate simultaneous transmission.
6. Enable time-slot scheduling.
7. Collect flow-level statistics using FlowMonitor.
8. Compare throughput, packet delivery and mean delay.

## Build and Execution

Install and configure ns-3 in a Linux or WSL environment.

Copy the C++ source file into the scratch directory of the ns-3 installation.

Run the baseline simulation:

    ./ns3 run "scratch/d2d-interference --management=0"

Run the interference management simulation:

    ./ns3 run "scratch/d2d-interference --management=1"

The simulation displays flow-level statistics for both communication pairs.

## Applications

- Wireless Interference Management
- Radio Resource Scheduling
- Device-to-Device Communication Research
- Wireless Network Performance Analysis
- MAC-Layer Communication
- LTE and 5G Resource Management Studies

## Scope and Limitations

The project implements D2D-style communication using IEEE 802.11g ad hoc networking rather than a standards-compliant LTE or 5G NR sidelink.

The scheduling mechanism uses separate application transmission intervals rather than a complete cellular MAC scheduling implementation.

The scheduled scenario transmits fewer packets due to shorter transmission intervals. Therefore, the results do not represent an identical offered-load comparison.

The reported throughput values are measured over individual flow intervals and should not be interpreted as aggregate network capacity improvements.

All performance values are obtained from the recorded simulation under selected network conditions.

## Conclusion

The simulation demonstrates the impact of shared-channel contention and time-slot scheduling on D2D-style wireless communication.

The scheduled scenario achieved approximately 94–96% reduction in mean delay under the tested conditions, illustrating the potential benefits of coordinated wireless resource allocation for latency-sensitive communication systems.
