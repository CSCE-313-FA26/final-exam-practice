#!/usr/bin/env python3
# pcap_report_solution.py  —  reference solution.
#
# One pass over the packets, testing layers and tallying. Sets de-duplicate the
# sources and ports; sorting makes the output deterministic. IP addresses are
# sorted by their four numbers (not as plain strings, so 10.0.0.9 < 10.0.0.10).
#
# Run:  python3 pcap_report_solution.py [capture.pcap]
import os, sys, logging
logging.getLogger("scapy.runtime").setLevel(logging.ERROR)
from scapy.all import rdpcap, IP, TCP, UDP, ICMP, ARP

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "sample.pcap")
packets = rdpcap(path)

ip_sources = set()
tcp_ports = set()
udp_count = 0
icmp_echo = 0
arp_req = 0
largest = 0

for p in packets:
    if IP in p:
        ip_sources.add(p[IP].src)
    if TCP in p:
        tcp_ports.add(int(p[TCP].dport))
    if UDP in p:
        udp_count += 1
    if ICMP in p and p[ICMP].type == 8:
        icmp_echo += 1
    if ARP in p and p[ARP].op == 1:
        arp_req += 1
    largest = max(largest, len(bytes(p)))

def ip_key(addr):
    return tuple(int(x) for x in addr.split("."))

print("packet_count:", len(packets))
print("ip_sources:", ",".join(sorted(ip_sources, key=ip_key)))
print("tcp_dest_ports:", ",".join(str(x) for x in sorted(tcp_ports)))
print("udp_packet_count:", udp_count)
print("icmp_echo_requests:", icmp_echo)
print("arp_requests:", arp_req)
print("largest_packet:", largest)
