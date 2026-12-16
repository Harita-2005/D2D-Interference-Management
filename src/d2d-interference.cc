#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/mobility-module.h"
#include "ns3/wifi-module.h"
#include "ns3/internet-module.h"
#include "ns3/applications-module.h"
#include "ns3/flow-monitor-module.h"
#include <iostream>
#include <iomanip>
using namespace ns3;
int main(int argc, char *argv[])
{
    bool management = false;
    double txPower = 16.0;
    CommandLine cmd(__FILE__);
    cmd.AddValue("management",
    "Enable time-slot interference management",
    management);
    cmd.AddValue("txPower", "Transmit power in dBm", txPower);
    cmd.Parse(argc, argv);
    NodeContainer nodes;
    nodes.Create(4);
    // Tx1, Rx1, Tx2, Rx2
    MobilityHelper mobility;
    Ptr<ListPositionAllocator> positions =
    CreateObject<ListPositionAllocator>();
    positions->Add(Vector(0, 0, 0));
    positions->Add(Vector(5, 0, 0));
    positions->Add(Vector(0, 2, 0));
    positions->Add(Vector(5, 2, 0));
    mobility.SetPositionAllocator(positions);
    mobility.SetMobilityModel(
    "ns3::ConstantPositionMobilityModel");
    mobility.Install(nodes);
    WifiHelper wifi;
    wifi.SetStandard(WIFI_STANDARD_80211g);
    wifi.SetRemoteStationManager(
    "ns3::ConstantRateWifiManager",
    "DataMode", StringValue("ErpOfdmRate6Mbps"),
    "ControlMode", StringValue("ErpOfdmRate6Mbps"));
    YansWifiChannelHelper channel;
    channel.SetPropagationDelay(
    "ns3::ConstantSpeedPropagationDelayModel");
    channel.AddPropagationLoss(
    "ns3::LogDistancePropagationLossModel",
    "Exponent", DoubleValue(3.0),
    "ReferenceDistance", DoubleValue(1.0),
    "ReferenceLoss", DoubleValue(46.6777));
    YansWifiPhyHelper phy;
    phy.SetChannel(channel.Create());
    phy.Set("TxPowerStart", DoubleValue(txPower));
    phy.Set("TxPowerEnd", DoubleValue(txPower));
    WifiMacHelper mac;
    mac.SetType("ns3::AdhocWifiMac");
    NetDeviceContainer devices = wifi.Install(phy, mac, nodes);
    InternetStackHelper internet;
    internet.Install(nodes);
    Ipv4AddressHelper address;
    address.SetBase("10.1.0.0", "255.255.255.0");
    Ipv4InterfaceContainer interfaces = address.Assign(devices);
    const uint16_t port1 = 9000;
    const uint16_t port2 = 9001;
    // Receiver 1
    PacketSinkHelper sink1(
    "ns3::UdpSocketFactory",
    InetSocketAddress(Ipv4Address::GetAny(), port1));
    ApplicationContainer receiver1 = sink1.Install(nodes.Get(1));
    receiver1.Start(Seconds(0.5));
    receiver1.Stop(Seconds(10.0));
    // Sender 1
    OnOffHelper app1(
    "ns3::UdpSocketFactory",
    InetSocketAddress(interfaces.GetAddress(1), port1));
    app1.SetAttribute("DataRate", StringValue("2Mbps"));
    app1.SetAttribute("PacketSize", UintegerValue(512));
    ApplicationContainer sender1 = app1.Install(nodes.Get(0));
    sender1.Start(Seconds(1.0));
    sender1.Stop(Seconds(management ? 5.0 : 9.0));
    // Receiver 2
    PacketSinkHelper sink2(
    "ns3::UdpSocketFactory",
    InetSocketAddress(Ipv4Address::GetAny(), port2));
    ApplicationContainer receiver2 = sink2.Install(nodes.Get(3));
    receiver2.Start(Seconds(0.5));
    receiver2.Stop(Seconds(10.0));
    // Sender 2: simultaneous without management,
    // scheduled after Pair 1 when management is enabled.
    OnOffHelper app2(
    "ns3::UdpSocketFactory",
    InetSocketAddress(interfaces.GetAddress(3), port2));
    app2.SetAttribute("DataRate", StringValue("2Mbps"));
    app2.SetAttribute("PacketSize", UintegerValue(512));
    ApplicationContainer sender2 = app2.Install(nodes.Get(2));
    sender2.Start(Seconds(management ? 5.1 : 1.0));
    sender2.Stop(Seconds(9.0));
    FlowMonitorHelper flowHelper;
    Ptr<FlowMonitor> monitor = flowHelper.InstallAll();
    Simulator::Stop(Seconds(10.0));
    Simulator::Run();
    monitor->CheckForLostPackets();
    Ptr<Ipv4FlowClassifier> classifier =
    DynamicCast<Ipv4FlowClassifier>(flowHelper.GetClassifier());
    std::cout << "\n===== D2D INTERFERENCE MANAGEMENT =====\n";
    std::cout << "Scenario: "
    << (management
    ? "Time-slot scheduling enabled"
    : "Both pairs transmit simultaneously")
    << "\nTransmit power: " << txPower << " dBm\n\n";
    std::cout << std::left
    << std::setw(10) << "Flow"
    << std::setw(12) << "Tx packets"
    << std::setw(12) << "Rx packets"
    << std::setw(10) << "Lost"
    << std::setw(17) << "Throughput(Mbps)"
    << "Mean delay(ms)\n";
    auto stats = monitor->GetFlowStats();
    for (const auto &entry : stats)
    {
        Ipv4FlowClassifier::FiveTuple tuple =
        classifier->FindFlow(entry.first);
        if (tuple.destinationPort != port1 &&
        tuple.destinationPort != port2)
        continue;
        const FlowMonitor::FlowStats &s = entry.second;
        double throughput = 0.0;
        double delay = 0.0;
        if (s.timeLastRxPacket > s.timeFirstTxPacket)
        {
            double duration =
            (s.timeLastRxPacket -
            s.timeFirstTxPacket).GetSeconds();
            throughput = s.rxBytes * 8.0 / duration / 1e6;
        }
        if (s.rxPackets > 0)
        delay = s.delaySum.GetSeconds() * 1000.0 / s.rxPackets;
        std::cout << std::left
        << std::setw(10)
        << (tuple.destinationPort == port1
        ? "Pair 1" : "Pair 2")
        << std::setw(12) << s.txPackets
        << std::setw(12) << s.rxPackets
        << std::setw(10) << s.lostPackets
        << std::setw(17) << std::fixed
        << std::setprecision(3) << throughput
        << std::setprecision(3) << delay << "\n";
    }
    std::cout << "\nSimulation completed.\n";
    Simulator::Destroy();
    return 0;
}
