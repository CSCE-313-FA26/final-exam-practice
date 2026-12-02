#!/usr/bin/env python3
# syn_filter_solution.py  —  warm-up solution.
#
# SYN is bit 0x02 of the TCP flags, ACK is bit 0x10. A connection attempt has SYN
# set and ACK clear. Testing the bits works whether flags prints as "S", "SA", ...
#
# Run:  python3 syn_filter_solution.py [capture.pcap]
import os, sys, logging
logging.getLogger("scapy.runtime").setLevel(logging.ERROR)
from scapy.all import rdpcap, TCP

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "sample.pcap")
packets = rdpcap(path)

for p in packets:
    if TCP in p:
        flags = p[TCP].flags
        if (flags & 0x02) and not (flags & 0x10):   # SYN set, ACK clear
            print(p[TCP].dport)
