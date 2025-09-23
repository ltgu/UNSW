# lab02

## Exercise 3

### Question 1: What is the status code and phrase returned from the server to the client browser?

- Status Code 200
- Response Phrase OK

![alt text](image.png)
![alt text](image-1.png)

### Question 2: When was the HTML file the browser retrieves last modified at the server? Does the response also contain a DATE header? How are these two fields different?

- Last modified Tue, 23 Sep 2003 05:29:50 GMT
- Yes, the date is the date that the server responded with the message. Last modified is when the resource (i.e. HTML file itself) was last changed on the server

### Question 3: Is the connection established between the browser and the server persistent or non-persistent? How can you infer this?

- Persistent, both the request and response connection headers are Keep-Alive

### Question 4: How many bytes of content are being returned to the browser?

- 73 bytes

### Question 5: What is the data contained inside the HTTP response packet?

![alt text](image-2.png)

## Exercise 4

### Question 1: Inspect the contents of the first HTTP GET request from the browser to the server. Do you see an “IF-MODIFIED-SINCE” line in the HTTP GET?

- No

![alt text](image-3.png)

### Question 2: Does the HTTP response from the server indicate the last time the requested file was modified?

- Yes

![alt text](image-4.png)

### Question 3: Now inspect the contents of the second HTTP GET request from the browser to the server. Do you see the “IF-MODIFIED-SINCE:” and “IF-NONE-MATCH” lines in the HTTP GET? If so, what information is contained in these header lines?

- Yes:
  - IF-MODIFIED-SINCE contains date of "LAST-MODIFIED" from the previous message
  - IF-NONE-MATCH contains an etag value

![alt text](image-5.png)

### Question 4: What is the HTTP status code and phrase returned from the server in response to this second HTTP GET? Did the server explicitly return the file's contents? Explain.

- 304 Not Modified
- Since the file hadn't been modified based on “IF-MODIFIED-SINCE” and “IF-NONE-MATCH” values in the request headers, the server did not return the file as the client still has the previous copy.

![alt text](image-6.png)

### Question 5: What is the value of the Etag field in the 2nd response message, and how is it used? Is the Etag value the same as in the 1st response?

- The Etag in the 2nd response " ETag: "1bfef-173-8f4ae900" is the same value as the Etag from the 1st response. In this instance it is used to compare the server resource from the locally available version to determine if the resource needs to retransmitted, or if a cached version can be used.

## Exercise 5

![alt text](image-7.png)
![alt text](image-8.png)