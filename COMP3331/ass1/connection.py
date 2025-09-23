"""
    Threaded connections component for Assignment 1
    Python 3
    coding: utf-8

    Author: Louie Tianle Gu (z5419487)
"""

from socket import *
from threading import Thread

import re
import time

from client import Client
from connection_helper import get_headers

MAX_RECV = 1024
ZID = "z5419487"

class ConnectionThread(Thread):
    def __init__(self, client_socket, client_address, timeout, cache, port, debug):
        Thread.__init__(self)
        self.client_address = client_address
        self.client_socket = client_socket
        self.timeout = timeout
        self.cache = cache
        self.port = port
        self.debug = debug

        if self.debug: print("===== New connection created for: ", client_address)
        self.client_alive = True

    def run(self):
        try:
            received_data = b""
            while self.client_alive:
                # keep connection open for up to timeout period
                self.client_socket.settimeout(self.timeout)
                data = self.client_socket.recv(MAX_RECV)
                self.client_socket.settimeout(None)

                self.cache_status = "-"

                # if request empty, kill connection
                if data == b"":
                    self.client_alive = False
                    break

                received_data = received_data + data

                if self.debug:
                    print("\n--- received:\n")
                    print(received_data.decode())
                    print("\n--- end\n")

                received = received_data.split(b"\r\n\r\n")
                # not yet end of request
                if len(received) == 1:
                    continue

                # get header section
                request = re.split(r"\r\n", received[0].decode())

                # get method + address
                message = request[0]
                try:
                    method, target, protocol = message.split(" ")
                except:
                    continue

                # get headers
                headers = get_headers(message, request)

                # wait for body to be received
                if method == "POST" and "content-length" in headers:
                    if len(received[1]) < int(headers["content-length"]):
                        continue

                # headers error handling
                if not "host" in headers:
                    if method == "GET":
                        self.cache_status = "M"
                    self.error_response(message, 400, "no host")
                    received_data = b""
                    continue

                # scuffed http or https conversion to origin form
                port = 0
                address = re.split("https://", target)
                if address[0] != "":
                    address = re.split("http://", target)
                    port = 80

                # get port number if exists
                if len(address) > 1:
                    split = address[1].split(":")
                    if len(split) > 1:
                        trail = split[1]
                        port = int(trail.split("/")[0])

                if method == "CONNECT" and port != 443:
                    self.error_response(message, 400, "invalid port")
                    received_data = b""

                host = headers["host"]
                if host == "":
                    if method == "GET" and headers["host"] == "":
                        self.cache_status = "M"
                    self.error_response(message, 400, "no host")
                    received_data = b""
                    continue

                # loop detection
                if self.debug: print(host, port, self.port)
                if host == "127.0.0.1" or host == "localhost":
                    if port == self.port:
                        self.error_response(message, 421, "proxy address")
                        received_data = b""
                        continue

                origin = "/"
                # assume origin form if http nor https match
                if address[0] == "":
                    origin = address[1].replace(f"{host}", "")
                else:
                    origin = target

                # handle if port was specified in host field instead
                split_host = host.split(":")
                if len(split_host) > 1:
                    host = split_host[0]
                    port = int(split_host[1])

                if self.debug: print(f"origin: {origin}")

                # close connection after if specified
                if "connection" in headers:
                    if headers["connection"] == "close":
                        self.client_alive = False

                # change connection headers
                headers["connection"] = "close"
                headers.pop('proxy-connection', None)
                if not "via" in headers:
                    headers["via"] = f"1.1 {ZID}"
                else:
                    headers["via"] = str(headers["via"]) + f", 1.1 {ZID}"

                # establish client connection with remote server
                client = Client(host, port, method, protocol, headers, self.cache, self.timeout, self.debug)
                if method == "GET":
                    self.status_code, self.response, self.file_size, self.cache_status = client.get(origin)
                elif method == "HEAD":
                    self.status_code, self.response, self.file_size = client.head(origin)
                elif method == "POST":
                    content = received[1]
                    self.status_code, self.response, self.file_size = client.post(origin, content)
                else:
                    self.error_response(message, 501, "not implemented")
                    received_data = b""
                    continue

                if self.debug: print(f"\n--- response {self.file_size}B\n{self.response}\n--- end\n")

                if self.status_code == 504:
                    self.error_response(message, 504, "timed out")
                    received_data = b""
                    continue

                if self.status_code == 502:
                    self.error_response(message, 502, self.response)
                    received_data = b""
                    continue

                self.client_socket.send(self.response)
                self.print_log(message, self.status_code, self.file_size)

                received_data = b""

        except TimeoutError:
            self.client_alive = False

        finally:
            self.client_socket.close()
            if self.debug: print("===== client disconnected - ", self.client_address)

    def error_response(self, message, status, reason):
        error_message = ""
        if status == 400:
            error_message = b"HTTP/1.1 400 Bad Request\r\n"
        elif status == 421:
            error_message = b"HTTP/1.1 421 Misdirected Request\r\n"
        elif status == 502:
            error_message = b"HTTP/1.1 502 Bad Gateway\r\n"
        elif status == 504:
            error_message = b"HTTP/1.1 504 Gateway Timeout\r\n"
        else:
            error_message = b"HTTP/1.1 501 Not Implemented\r\n"

        length = len(reason)

        headers = {}
        headers["content-type"] = "text/plain"
        headers["content-length"] = length

        self.client_socket.send(error_message)
        self.send_headers(headers)
        self.client_socket.send(f"{reason}\r\n\r\n".encode())
        self.print_log(message, status, length)

    def print_log(self, message, status_code, file_size):
        # host port cache date request status bytes
        timestamp = time.strftime("%d/%b/%Y:%H:%M:%S %z")
        print(f"{self.client_address[0]} {self.client_address[1]}", end=" ")
        print(f"{self.cache_status} [{timestamp}]", end=" ")
        print(f"\"{message}\" {status_code} {file_size}")

    def send_headers(self, headers):
        for header in headers:
            self.client_socket.send(f"{header}: {headers[header]}\r\n".encode())