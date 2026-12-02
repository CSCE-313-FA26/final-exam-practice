#!/usr/bin/env python3
# make_sample.py  —  build a deterministic sample.pcap for the Scapy problems.
#
# Offline only (wrpcap needs no root). MACs and timestamps are pinned so the file
# is byte-stable from run to run and nothing real about this machine leaks into it.
#
# Run:  python3 make_sample.py        (writes sample.pcap next to this script)
import logging
logging.getLogger("scapy.runtime").setLevel(logging.ERROR)
from scapy.all import Ether, ARP, IP, TCP, UDP, ICMP, DNS, DNSQR, Raw, wrpcap

def E():
    return Ether(src="02:00:00:00:00:11", dst="02:00:00:00:00:22")

pkts = []
def add(p):
    p.time = 1000 + len(pkts)     # fixed, increasing timestamps
    pkts.append(p)

# TCP: connection attempts to a few ports, one handshake, one data segment,
# and some traffic from a second host.
add(E()/IP(src="10.0.0.5", dst="10.0.0.9")/TCP(sport=40001, dport=22,  flags="S"))
add(E()/IP(src="10.0.0.5", dst="10.0.0.9")/TCP(sport=40002, dport=80,  flags="S"))
add(E()/IP(src="10.0.0.9", dst="10.0.0.5")/TCP(sport=80,    dport=40002, flags="SA"))  # reply, not SYN-only
add(E()/IP(src="10.0.0.5", dst="10.0.0.9")/TCP(sport=40002, dport=80,  flags="A"))
add(E()/IP(src="10.0.0.5", dst="10.0.0.9")/TCP(sport=40002, dport=80,  flags="PA")/Raw(load=b"GET / HTTP/1.0\r\n\r\n"))
add(E()/IP(src="10.0.0.7", dst="10.0.0.9")/TCP(sport=50010, dport=443, flags="S"))
add(E()/IP(src="10.0.0.7", dst="10.0.0.9")/TCP(sport=50011, dport=80,  flags="S"))

# UDP: two DNS queries and one raw datagram.
add(E()/IP(src="10.0.0.5", dst="8.8.8.8")/UDP(sport=50000, dport=53)/DNS(rd=1, qd=DNSQR(qname="tamu.edu")))
add(E()/IP(src="10.0.0.7", dst="8.8.8.8")/UDP(sport=50001, dport=53)/DNS(rd=1, qd=DNSQR(qname="scapy.net")))
add(E()/IP(src="10.0.0.5", dst="10.0.0.9")/UDP(sport=6000, dport=7000)/Raw(load=b"hello over udp"))

# ICMP: two echo requests and one reply.
add(E()/IP(src="10.0.0.5", dst="10.0.0.1")/ICMP(type=8))
add(E()/IP(src="10.0.0.1", dst="10.0.0.5")/ICMP(type=0))
add(E()/IP(src="10.0.0.5", dst="10.0.0.2")/ICMP(type=8))

# ARP: one who-has (request) and one reply. Pin hwsrc/hwdst explicitly — Scapy
# otherwise fills hwsrc with this machine's real interface MAC.
add(E()/ARP(op=1, hwsrc="02:00:00:00:00:11", psrc="10.0.0.5",
            hwdst="00:00:00:00:00:00", pdst="10.0.0.1"))
add(E()/ARP(op=2, hwsrc="02:00:00:00:00:22", psrc="10.0.0.1",
            hwdst="02:00:00:00:00:11", pdst="10.0.0.5"))

if __name__ == "__main__":
    wrpcap("sample.pcap", pkts)
    print("wrote sample.pcap with", len(pkts), "packets")
