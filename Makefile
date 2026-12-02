# Final Exam Practice — build and run the reference solutions.
#
#   make            build and run every C++ and Scapy solution
#   make concurrency / framing / scapy    just that topic
#   make sample     regenerate scapy/sample.pcap
#   make clean      remove built binaries and __pycache__
#
# The *_problem.* files are yours to fill in; this Makefile runs the *_solution.*
# files so you can compare. Build a problem file the same way, e.g.
#   g++ -std=c++17 -Wall -pthread concurrency/blocking_queue_problem.cpp -o bq && ./bq
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread
PY       = python3

.PHONY: all solutions concurrency framing scapy sample clean

all: solutions
solutions: concurrency framing scapy

concurrency:
	@echo "== concurrency: race_fix =="
	$(CXX) $(CXXFLAGS) concurrency/race_fix_solution.cpp -o concurrency/race_fix
	./concurrency/race_fix
	@echo "== concurrency: blocking_queue =="
	$(CXX) $(CXXFLAGS) concurrency/blocking_queue_solution.cpp -o concurrency/blocking_queue
	./concurrency/blocking_queue

framing:
	@echo "== framing: reassemble =="
	$(CXX) $(CXXFLAGS) framing/reassemble_solution.cpp -o framing/reassemble
	./framing/reassemble

scapy:
	@echo "== scapy: syn_filter =="
	cd scapy && $(PY) syn_filter_solution.py
	@echo "== scapy: dns_names =="
	cd scapy && $(PY) dns_names_solution.py
	@echo "== scapy: pcap_report =="
	cd scapy && $(PY) pcap_report_solution.py

sample:
	cd scapy && $(PY) make_sample.py

clean:
	rm -f concurrency/race_fix concurrency/blocking_queue framing/reassemble
	rm -rf scapy/__pycache__
