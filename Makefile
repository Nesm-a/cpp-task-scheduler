test:
	g++ -std=c++17 -Wall -DTESTING -o /tmp/sched_test scheduler.cpp && /tmp/sched_test

run:
	g++ -std=c++17 -o /tmp/sched scheduler.cpp && /tmp/sched
