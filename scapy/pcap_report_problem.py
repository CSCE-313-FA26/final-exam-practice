#!/usr/bin/env python3
# pcap_report_problem.py  —  read a capture offline and print a summary.
#
# Print exactly these seven labelled lines, in this order:
#
#   packet_count: <N>              total number of packets
#   ip_sources: a,b,c              sorted, de-duplicated IP source addresses
#   tcp_dest_ports: 22,80,...      sorted, de-duplicated TCP destination ports
#   udp_packet_count: <N>          packets that have a UDP layer
#   icmp_echo_requests: <N>        ICMP packets whose type == 8
#   arp_requests: <N>              ARP packets whose op == 1 (who-has)
#   largest_packet: <N>            byte length of the longest packet, len(bytes(p))
#
# Sort the two lists numerically where they are numbers (ports) and as text where
# they are addresses, and join each with commas and no spaces.
#
# Run:  python3 pcap_report_problem.py             (uses sample.pcap beside this file)
#       python3 pcap_report_problem.py other.pcap
import os, sys, logging
logging.getLogger("scapy.runtime").setLevel(logging.ERROR)
from scapy.all import rdpcap, IP, TCP, UDP, ICMP, ARP

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "sample.pcap")
packets = rdpcap(path)

# TODO: walk `packets` once, collect what each line needs, then print the seven
#       lines. Suggested tools: a set for the IP sources and TCP ports, plain
#       counters for the three counts, and max(len(bytes(p)) ...) for the largest.
#
# print("packet_count:", ...)
# print("ip_sources:", ",".join(...))
# print("tcp_dest_ports:", ",".join(...))
# print("udp_packet_count:", ...)
# print("icmp_echo_requests:", ...)
# print("arp_requests:", ...)
# print("largest_packet:", ...)
