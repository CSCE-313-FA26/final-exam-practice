# scapy

Offline packet analysis — **no root, no live interface**. Every program reads a
saved capture, which is exactly how you analyse traffic on the lab machines.

`sample.pcap` is built deterministically by `make_sample.py` (pinned MACs and
timestamps, nothing real about the machine). Regenerate it with `make sample`, or
run any program against your own capture by passing a path:

```
python3 pcap_report_solution.py some_other.pcap
```

## syn_filter (warm-up)

Print the `dport` of every TCP **connection attempt** — SYN set, ACK clear. A
SYN-ACK has both flags set and must be skipped. Test the bits
(`(flags & 0x02) and not (flags & 0x10)`), not the printed string.

```
python3 syn_filter_solution.py
22
80
443
80
```

## dns_names (warm-up)

Print each DNS **query** name, trailing dot removed. `qname` is `bytes`, so
`.decode()` it and `.rstrip(".")`.

```
python3 dns_names_solution.py
tamu.edu
scapy.net
```

## pcap_report (exam-style)

Walk the capture once and print a labelled summary:

```
python3 pcap_report_solution.py
packet_count: 15
ip_sources: 10.0.0.1,10.0.0.5,10.0.0.7,10.0.0.9
tcp_dest_ports: 22,80,443,40002
udp_packet_count: 3
icmp_echo_requests: 2
arp_requests: 1
largest_packet: 72
```

What it exercises: layer tests (`IP in p`, `TCP in p`, `UDP in p`, `ICMP in p`,
`ARP in p`), reading fields (`p[IP].src`, `p[TCP].dport`, `p[ICMP].type`,
`p[ARP].op`), de-duplicating with a `set`, sorting for a deterministic answer
(note IP addresses sort by their four numbers, so `10.0.0.9` comes before
`10.0.0.10`), and `len(bytes(p))` for a packet's size.

For more Scapy drills — building and dissecting packets — see the `scapy-practice`
repo.
