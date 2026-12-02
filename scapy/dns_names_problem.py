#!/usr/bin/env python3
# dns_names_problem.py  —  warm-up.
#
# Print the query name of every DNS *question* packet (a request, not a reply),
# one per line, with the trailing dot removed (e.g. "tamu.edu", not "tamu.edu.").
#
# Run:  python3 dns_names_problem.py               (uses sample.pcap beside this file)
#       python3 dns_names_problem.py other.pcap
import os, sys, logging
logging.getLogger("scapy.runtime").setLevel(logging.ERROR)
from scapy.all import rdpcap, DNS, DNSQR

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "sample.pcap")
packets = rdpcap(path)

for p in packets:
    if p.haslayer(DNS):
        # TODO: if this is a query (p[DNS].qr == 0) with a question (p[DNS].qd is
        #       not None), print p[DNSQR].qname. It is bytes, so .decode() it, and
        #       strip the trailing "." with .rstrip(".").
        pass
