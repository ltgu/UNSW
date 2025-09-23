# Lab 5

## Exercise 1

### Question 1

#### (a) In this case, what is the maximum size of the congestion window that the TCP flow reaches?

- Max window size reaches 100

#### (b) What does the TCP flow do when the congestion window reaches this value? Why?

- The TCP window size gets reduced sharply because the packets start getting dropped due to the increasing window size

#### (c) What happens next?

- Slow-start again, increasing until threshold, then AMID until queue is full and packets are dropped again. Window size is then reduced and process repeats

![alt text](image.png)

### Question 2

- Average packets per second ~ 190
- Throughput (inc. headers) = 190 * (500 + 20 + 20) = 102.6KB/S = 820.8kbps
- Throughput (payload only) = 190 * 500 = 95000 = 95KB/s = 760Kbps

 ![alt text](image-1.png)

### Question 3

- Reno hits zero once as opposed to Tahoe. Reno skips slow-start, instead halving the current window size at a congestion event. Window size increase is linear. Average throughput is higher at just above 200 packets/second

![alt text](image-2.png)
![alt text](image-3.png)

## Exercise 2

### Question 1: Why is the throughput achieved by flow tcp2 higher than tcp1 between 6 sec to 8 sec?

- n7 to n3 finished so more resources for n3 to n5, but n7 to n0 is still competing for resources with n0 to n5

### Question 2: Why does the throughput for flow tcp1 fluctuate between a time span of 0.5 sec to 2 sec?

- TCP congestion control at slow-start stage increasing window size as this is the only flow at this time

![alt text](image-4.png)

## Exercise 3:

### Question 1: Which nodes communicate with which other nodes? Which route do the packets follow? Does it change over time?

- 0->1->4->5 and 2->3->5 with no change

### Question 2: What happens at time 1.0 and time 1.2? Does the route between the communicating nodes change as a result?

- Link 1->4 goes down, packets wait at 1. 2->5 still good

### Question 3: Did you observe additional traffic compared to Step 3 above? How does the network react to the changes that take place at time 1.0 and time 1.2 now?

- Yes, when 1->4 went down, 0->5 was rerouted through 0->1->2->3->5

### Question 4: How does this change affect the routing? Explain why.

- The cost for 0->1->4->5 was increased, so 0->5 uses 0->1->2->3->5 instead

### Question 5: Describe what happens and deduce the effect of the line you just uncommented.

- 0->5 is the same cost, but 2->3->5 and 2->1->4->5 now cost the same. Enabling multiPath_ now splits equally between the 2 paths