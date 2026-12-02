#!/usr/bin/env python3
# dns_names_solution.py  —  warm-up solution.
#
# Run:  python3 dns_names_solution.py [capture.pcap]
import os, sys, logging
logging.getLogger("scapy.runtime").setLevel(logging.ERROR)
from scapy.all import rdpcap, DNS, DNSQR

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "sample.pcap")
packets = rdpcap(path)

for p in packets:
    if p.haslayer(DNS) and p[DNS].qr == 0 and p[DNS].qd is not None:
        name = p[DNSQR].qname
        if isinstance(name, bytes):
            name = name.decode()
        print(name.rstrip("."))
