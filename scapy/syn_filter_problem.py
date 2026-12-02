#!/usr/bin/env python3
# syn_filter_problem.py  —  warm-up.
#
# Print the destination port of every TCP packet that is a *connection attempt*:
# the SYN flag set and the ACK flag clear. One port per line.
#
# A SYN-ACK (a server's reply) has both flags set, so it must NOT be printed.
#
# Run:  python3 syn_filter_problem.py              (uses sample.pcap beside this file)
#       python3 syn_filter_problem.py other.pcap
import os, sys, logging
logging.getLogger("scapy.runtime").setLevel(logging.ERROR)
from scapy.all import rdpcap, TCP

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "sample.pcap")
packets = rdpcap(path)

for p in packets:
    if TCP in p:
        pass  # TODO: if this packet is a SYN-only packet, print p[TCP].dport
