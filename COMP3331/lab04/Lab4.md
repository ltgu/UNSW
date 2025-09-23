# Lab 4


## Exercise 1

### Question 1 . What is the IP address of gaia.cs.umass.edu? On what port number is it sending and receiving TCP segments for this connection? What are the IP address and TCP port numbers used by the client computer (source) that is transferring the file to gaia.cs.umass.edu?

- gaia.cs.umass.edu is 128.119.245.12 receiving on port 80
- client is 192.168.1.102 sending on port 1161

![alt text](image.png)

### Question 2 . What is the sequence number of the TCP segment containing the HTTP POST command?
- Seq=232129013

![alt text](image-1.png)

### Question 3. Consider the TCP segment containing the HTTP POST as the first segment in the TCP connection.

(a) What are the sequence numbers of the first six segments in the TCP connection (including the segment containing the HTTP POST) sent from the client to the webserver (Do not consider the ACKs received from the server as part of these six segments)?

|No.|	Seq
|---|---|
4	|232129013
5	|232129578
7	|232131038
8	|232132498
10	|232133958
11	|232135418


(b) At what time was each segment sent? When was the ACK for each segment received? Given the difference between when each TCP segment was sent and when its acknowledgement was received, what is the RTT value for each of the six segments?

![alt text](image-3.png)

(c) What is the EstimatedRTT value (see relevant parts of Section 3.5 or lecture slides) after receiving each ACK? Assume that the initial value of EstimatedRTT is equal to the measured RTT ( SampleRTT ) for the first segment and then is computed using the EstimatedRTT equation for all subsequent segments. Set alpha to 0.125.

![alt text](image-2.png)

(d) What is the length of each of the first six TCP segments?

- 565, 1460, 1460, 1460, 1460, 1460

![alt text](image-4.png)

### Question 4. What is the minimum amount of available buffer space advertised at the receiver for the entire trace? Does the lack of receiver buffer space ever throttle the sender?

- 5840
- No the sender is not trottled

![alt text](image-5.png)

### Question 5. Are there any retransmitted segments in the trace file? To answer this question, what did you check for (in the trace)?

- No. Checked for tcp.analysis.retransmission

![alt text](image-6.png)

### Question 6. How much data does the receiver typically acknowledge in an ACK? Can you identify cases where the receiver is ACKing every other received segment (recall the discussion about delayed acks from the lecture notes or Section 3.5 of the text)?

- 1460 bytes
- Each packet is ack'd until packet 60, where the ack is cumulative of 2 segments

![alt text](image-9.png)

### Question 7. What is the TCP connection's throughput (bytes transferred per unit of time during the connection)?

- Throughput = total data / total time
- = (232293103 - 232129013) / (5.455830 - 0.026477)
- = 30.223KB/s

![alt text](image-7.png)
![alt text](image-8.png)

## Exercise 2

### Question 1 . What is the sequence number of the TCP SYN segment that is used to initiate the TCP connection between the client computer and server?

- 281843618

### Question 2. What is the sequence number of the SYNACK segment sent by the server to the client computer in reply to the SYN? What is the value of the Acknowledgement field in the SYNACK segment? How did the server determine that value?

- Seq=1247095790 Ack=2818463619
- Ack = Seq of client + 1

### Question 3 . What is the sequence number of the ACK segment sent by the client computer in response to the SYNACK? What is the value of the Acknowledgment field in this ACK segment? Does this segment contain any data?

- Seq=2818463619 Ack=1247095791
- No data as the seq is the same

### Question 4 . Who has done the active close? Is it the client or the server? How you have determined this? What type of closure has been performed? 3 Segment (FIN/FINACK/ACK), 4 Segment (FIN/ACK/FIN/ACK) or Simultaneous close?

- Simultaneous close as both client and server sent FIN without receiving first. Also 304 Seq = 305 Ack, meaning no FIN was received first.

![alt text](image-10.png)

### Question 5 . How many data bytes have been transferred from the client to the server and from the server to the client during the whole duration of the connection? What relationship does this have with the Initial Sequence Number and the final ACK received from the other side?

- Seq can be used to calculate data sent to the other side, ack can be used to calculate data received from the other side

Total transfer = final - first - SYN - FIN

- Client -> Server = 2818463653 - 2818463618 - 2 = 33 bytes
- Server -> Client = 1247095832 - 1247095790 - 2 = 40 bytes