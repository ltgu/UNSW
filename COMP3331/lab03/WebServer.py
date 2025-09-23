#!/usr/bin/env python3

from socket import *
from sys import argv

import os

def main():
    port = int(argv[1])
    websocket = socket(AF_INET, SOCK_STREAM)
    websocket.bind(('localhost', port))
    websocket.listen(1)
    print(f"Listening on port {port}\n")
    print("------\n")
    while True:
        connection, addr = websocket.accept()
        response(connection)

def response(connection):
    data = connection.recv(1024)
    print(f"{data.decode()}")
    if data == b"":
        return
    try:
        file = data.split()[1][1:]
        with open(file, "rb") as f:
            connection.send(b"HTTP/1.1 200 OK\r\n")
            if 'jpeg' in str(file):
                connection.send(b"Content-Type: image/jpeg\r\n")
            elif "html" in str(file):
                connection.send(b"Content-Type: text/html\r\n")
            l = os.path.getsize(file)
            length = f"Content-Length: {l}\r\n\r\n"
            # print(length)
            connection.send(length.encode())
            connection.send(f.read())
            connection.send(b"\r\n\r\n")
        print(f"HTTP 200: {file.decode()}\n")
        connection.close()
    except IOError:
        print(f"HTTP 404: {file.decode()}\n")
        connection.send(b"HTTP/1.1 404 Not Found\r\n")
        connection.send(b"\r\n\r\n")
        connection.close()
    print("------\n")

if __name__ == "__main__":
    if len(argv) != 2:
        print("Usage: WebServer.py <port>")
        exit(1)

    main()
