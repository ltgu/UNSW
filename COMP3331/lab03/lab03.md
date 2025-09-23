# Lab 3

## Exercise 3

### Question 1. What is the IP address of www.amazon.com.au ? What type of DNS query is sent to get this answer?

![alt text](image-1.png)

- 108.158.18.86
- DNS A query

### Question 2. What is the canonical name for the webserver (i.e., www.amazon.com.au )? Suggest a reason for having an alias for this server.

- tp.04f01a85e-frontier.amazon.com.au, which is an alias for cf.04f01a85e-frontier.amazon.com.au
- No sane person will be able to memorise these internal server names. Alias gives a public facing name for the average person to access the resource

### Question 3. What can you make of the rest of the response/what is it used for (i.e., the details available in the DNS response (cookies and other fields))?

The rest of the response contains details about the operation requested. HEADER contains the details of the request, showing the request made was a query with no error, and with flags `qr rd ra` specifying query, recursion desired (returned in response meaning recursion supported), and that recursion is available.

### Question 4. What is the IP address of the local nameserver for your machine?

- 129.94.242.2 (from CSE)

### Question 5. What are the DNS nameservers for the " amazon.com.au ” domain (note: the domain name is amazon.com.au and not www.amazon.com.au . This is an example of what is referred to as the apex/naked domain)? Find their IP addresses. Which DNS query type is used to obtain this information?

![alt text](image-2.png)

- NS lookup is used. Servers are:

![alt text](image-3.png)

### Question 6. What is the DNS name associated with the IP address 9.9.9.9? Which DNS query type is used to obtain this information?

- dns9.quad9.net
- PTR query (reverse DNS lookup)

![alt text](image-4.png)

### Question 7. Run, dig and query the CSE nameserver (129.94.242.2) for the mail servers for yahoo.com (again, the domain name is yahoo.com, not www.yahoo.com ). Did you get an authoritative answer? Why? (HINT: Just because a response contains information in the authoritative part of the DNS response message does not mean it came from an authoritative name server. You should examine the flags in the response message to determine the answer)

![alt text](image-5.png)

- Not authoritive answer as no `AA` flag

### Question 8. Repeat the above (i.e. Question 7), but use one of the nameservers obtained in Question 5. What is the result?

![alt text](image-6.png)

- Query is `REFUSED`.

### Question 9. Obtain the authoritative answer for the mail servers for yahoo.com. What type of DNS query is sent to obtain this information?

![alt text](image-7.png)

- SOA lookup used to find DNS Start of Authority Record to find authority server. MX lookup is used on the authority server to find authoritative record

### Question 10. In this exercise, you simulate the iterative DNS query process to find the IP address of your machine (e.g. lyre00.cse.unsw.edu.au). If you are using VLAB then find the IP address of one of the following: lyre00.cse.unsw.edu.au, lyre01.cse.unsw.edu.au, flute00.cse.unsw.edu.au or flute01.cse.unsw.edu.au. First, find the name server (query type NS) of the "." domain (root domain). Query this nameserver to find the authoritative name server for the "au." domain. Query this second server to find the authoritative nameserver for the "edu.au." domain. Now query this nameserver to find the authoritative nameserver for "unsw.edu.au". Next, query the nameserver of unsw.edu.au to find the authoritative name server of cse.unsw.edu.au. Now, query the nameserver of cse.unsw.edu.au to find your host's IP address. How many DNS servers do you have to query for an authoritative answer?

![alt text](image-8.png)
![alt text](image-9.png)
![alt text](image-10.png)
![alt text](image-11.png)
![alt text](image-12.png)
![alt text](image-13.png)

- 5 DNS servers needed to be queried

### Question 11. Can one physical machine have several names and/or IP addresses associated with it?

- Yes

## Exercise 4: A Simple Web Server

### 1. Place a simple HTML file (index.html, without any hyperlinks) in the same directory as the server program.

![alt text](image-14.png)

### 2. Place multiple image files (.jpeg) in the same directory as the server program. Run the server program as indicated above. Open a web browser on the same machine.

![alt text](image-15.png)

### 3. Now try and request an object that does not exist in the server directory.

![alt text](image-16.png)