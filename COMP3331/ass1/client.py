"""
    Content request component for Assignment 1
    Python 3
    coding: utf-8

    Author: Louie Tianle Gu (z5419487)
"""

from socket import *
from connection_helper import get_headers

MAX_RECV = 1024
ZID = "z5419487"

class Client():
    def __init__(self, host, port, method, protocol, headers, cache, timeout, debug):
        self.host = host
        self.port = port
        self.method = method
        self.protocol = protocol
        self.headers = headers
        self.cache = cache
        self.timeout = timeout
        self.debug = debug

    def send(self, target, content, con_type):
        try:
            # define a socket for the client side, it would be used to communicate with the server
            client_socket = socket(AF_INET, SOCK_STREAM)

            # build connection with the server and send message to it
            client_socket.settimeout(self.timeout)
            client_socket.connect((self.host, self.port))
            client_socket.settimeout(None)

            # build request
            lines = []
            lines.append(f"{target}\r\n")
            # retrieve headers from dictionary and append to message string
            for header in self.headers:
                lines.append(f"{header}: {self.headers[header]}\r\n")
            lines.append("\r\n")

            message = "".join(map(str, lines))

            # append body if request has one
            if content:
                message = message.encode() + content + b"\r\n\r\n"
            else:
                message = message.encode()

            if self.debug: print(f"message:\n{message}")

            client_socket.sendall(message)

            # this receiving chunk should be broken into a separate function
            received_data = b""
            while True:
                # receive response from the server
                data = client_socket.recv(MAX_RECV)
                received_data = received_data + data
                received = received_data.split(b"\r\n\r\n")

                if self.debug:
                     print("\n --- received data:")
                     print(received_data)

                # not yet end of response
                if len(received) == 1 and con_type != "head":
                    continue
                elif b"\r\n\r\n" not in received_data:
                     continue

                # message + headers section of response
                response = received[0].split(b"\r\n")

                # reponse status code
                # assuming all responses are valid
                response_status = response[0].decode()
                status_elements = response_status.split(" ")
                status = status_elements[1]
                message = ""

                # if there is optional message
                # since spaces might be in message, need to concat
                if (len(status_elements) >= 3):
                    for i in range(2, len(status_elements)):
                        message = f"{message} {status_elements[i]}"

                # get headers
                split_data = received[0].decode()
                split_data = split_data.split("\r\n\r\n")
                headers = split_data[0].split("\r\n")
                response_headers = get_headers(response_status, headers)

                if not "via" in response_headers:
                    response_headers["via"] = f"1.1 {ZID}"
                else:
                    response_headers["via"] = str(headers["via"]) + f", 1.1 {ZID}"

                # correctly set content-length if body exists
                length = 0
                if con_type == "head":
                    return [status, received[0], length]
                elif "content-length" in response_headers:
                    if len(received[1]) < int(response_headers["content-length"]):
                        continue
                elif "content-length" in response_headers:
                    length = response_headers["content-length"]
                else:
                    if len(split_data) >= 2:
                        body = split_data[1]
                        length = len(body)
                        if self.debug: print(f"\n---\n{body}\n---\n")

                return [status, received_data, length]

        except TimeoutError:
                if self.method != "CONNECT":
                     return [504, "", ""]

        except ConnectionRefusedError:
                return [502, "connection refused", ""]

        except ConnectionResetError:
                if self.method != "CONNECT":
                    return [502, "closed unexpectedly", ""]

        # error resolving host
        except gaierror:
             return [502, "could not resolve", ""]

        except Exception as e:
                if self.debug:
                     print(f"\nException: {e}\n")
                return [502, "bad gateway", ""]

        finally:
            client_socket.close()

    def get(self, origin):
        # hit cache first
        cache_status = "M"
        address = f"{self.host}{origin}"
        if self.cache.hit(address):
            cache_status = "H"

        target = f"{self.method} {origin} {self.protocol}"
        response = self.send(target, "", "get")
        response.append(cache_status)

        return response

    def head(self, origin):
        target = f"{self.method} {origin} {self.protocol}"
        response = self.send(target, "", "head")
        status, received, length = response
        received = received + b"\r\n\r\n"

        return [status, received, length]

    def post(self, origin, content):
        target = f"{self.method} {origin} {self.protocol}"
        response = self.send(target, content, "post")

        return response