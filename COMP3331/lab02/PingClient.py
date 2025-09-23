#!/usr/bin/env python3

from socket import *
from random import randint
from time import time
from sys import argv
from statistics import mean

def main():
    host = argv[1]
    port = int(argv[2])

    client_socket = socket(AF_INET, SOCK_DGRAM)
    client_socket.settimeout(0.6)

    seq = randint(40000, 50000 - 15)
    rtts = []

    transmission_start = time() * 1000

    for i in range(0, 15):
        start_time = time() * 1000
        message = f"PING {str(seq)} {str(start_time)}\r\n"
        client_socket.sendto(message.encode("utf-8"), (host, port))

        try:
            client_socket.recvfrom(2048)
            get_time = time() * 1000
            use_time = get_time - start_time
            rtts.append(use_time)
            print(f"Ping to {host}, seq = {seq}, rtt = {int(use_time)} ms")

        except timeout:
            print(f"Ping to {host}, seq = {seq}, timeout")

        seq += 1

    transmission_end = time() * 1000

    received = len(rtts)

    if (received > 0) :
        loss = (1 - (received / 15)) * 100

        min_rtt = min(rtts)
        max_rtt = max(rtts)
        avg_rtt = mean(rtts)

        diffs = [abs(rtts[i] - rtts[i - 1]) for i in range(1, len(rtts))]
        jitter = sum(diffs) / len(diffs)

    else:
        loss = 100
        min_rtt = max_rtt = avg_rtt = jitter = 0

    print(f"Packet loss: {loss:.0f}%")
    print(f"Minimum RTT: {int(min_rtt)} ms, Maximum RTT: {int(max_rtt)} ms, Average RTT: {int(avg_rtt)} ms")
    print(f"Total transmission time: {int(transmission_end - transmission_start)} ms")
    print(f"Jitter: {int(jitter)} ms")


    client_socket.close()

if __name__ == "__main__":
    if argv[0] != 3:
        print("Usage: PingClient.py <host> <port>")
        exit(1)

    main()