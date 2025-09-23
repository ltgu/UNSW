"""
    Assignment 1 - Simple HTTP 1.1 Proxy
    Python 3
    Usage: python3 proxy.py <port> <timeout> <max_object_size> <max_cache_size>
    coding: utf-8

    Author: Louie Tianle Gu (z5419487)
"""

from connection import ConnectionThread
from cache import Cache

from socket import *
from sys import argv

if len(argv) != 5:
    print("Usage: python3 proxy.py <port> <timeout> <max_object_size> <max_cache_size>")
    exit(1)

PORT = int(argv[1])
TIMEOUT = int(argv[2])
MAX_OBJECT_SIZE = int(argv[3])
MAX_CACHE_SIZE = int(argv[4])

DEBUG = False

# create cache
cache = Cache(MAX_OBJECT_SIZE, MAX_CACHE_SIZE)

# create socket for accepting connections
listen_socket = socket(AF_INET, SOCK_STREAM)
listen_socket.bind(('localhost', PORT))

# listen for incoming connections
listen_socket.listen(1)
if DEBUG: print(f"Listening on port {PORT}\n")
if DEBUG: print("=====\n")

while True:
    client_socket, client_address = listen_socket.accept()
    client_thread = ConnectionThread(client_socket, client_address, TIMEOUT, cache, PORT, DEBUG)
    client_thread.start()