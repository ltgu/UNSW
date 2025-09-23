# Lab 01

z5419487

## Exercise 1

Use the nslookup command from the "Tools of the Trade" and answer the following questions:

   1. Which is the IP address of the website www.telstra.com.au? In your opinion, what is the reason for having several IP addresses as an output? You can ignore any IPv6 addresses.
      - Multiple nameservers provide redundancy and load balancing.
   2. Find out the name of the IP address 127.0.0.1. What is special about this IP address?
      - 127.0.0.1 is the loopback (localhost) address. It is used by a machine to refer to itself.

![alt text](image-1.png)

## Exercise 2

Are the following hosts reachable from your machine by using ping? If you observe that some hosts are unreachable, can you explain why? Check if the addresses unreachable by the ping command are reachable from the Web browser.
   - www.google.co.uk - yes
   - www.utoronto.ca - yes
   - www.wikipedia.org - yes
   - ec.ho - no, "Name or service not known". Not a valid TLD
   - west.cn - yes
   - defence.gov.au - no, reachable via browser. possibly firewall configuration blocking ICMP
   - yes.no - yes
   - one.one.one.one - yes
   - theguardian.com - yes
   - xn--i-7iq.ws - yes

## Exercise 3

1. Run traceroute (s) on your machine to tum.de (NOT www.tum.de ) . You might slightly different outputs and your tutor will explain why.
   1. How many routers are there between your workstation and tum.de? How many routers along the path are part of the UNSW network?
      - Up to 17 routers, first 4 (5 using alternative route) appear to be from UNSW (first 2 public, second 2 private IP addresses)
   2. Which router is the first router outside of Australia?
      - lag-1-0.rt0.lon.uk.geant.net (62.40.98.60)
   3. Which router is the first router to be found in UK?
      - lag-1-0.rt0.lon.uk.geant.net (62.40.98.60)

![alt text](image-17.png)

2. Run a traceroute from your machine to the following destinations: (i) www.ucla.edu (ii) www.u-tokyo.ac.jp and (iii) www.lancaster.ac.uk
   1. At which router do the paths from your machine to these three destinations diverge (i.e. which is the last router they have in common)? Find out further details about this router.
      - Last router in common is 138.44.18.70. This IP belongs to a NetRange registered to the Asia Pacific Network Information Centre. This specific router is registered to the Australian Academic and Research Network and is located at the Australian Academic and Research Network Building 9, Banks Street, Yarralumla, ACT 2600
   2. Is the number of hops on each path proportional to the physical distance?
      - No, there are less hops to the UK server despite being geographically further away than Tokyo

```
#
# ARIN WHOIS data and services are subject to the Terms of Use
# available at: https://www.arin.net/resources/registry/whois/tou/
#
# If you see inaccuracies in the results, please report at
# https://www.arin.net/resources/registry/whois/inaccuracy_reporting/
#
# Copyright 1997-2025, American Registry for Internet Numbers, Ltd.
#


NetRange:       138.44.0.0 - 138.44.255.255
CIDR:           138.44.0.0/16
NetName:        APNIC-ERX-138-44-0-0
NetHandle:      NET-138-44-0-0-1
Parent:         NET138 (NET-138-0-0-0-0)
NetType:        Early Registrations, Transferred to APNIC
OriginAS:       
Organization:   Asia Pacific Network Information Centre (APNIC)
RegDate:        2003-12-11
Updated:        2009-10-08
Comment:        This IP address range is not registered in the ARIN database.
Comment:        This range was transferred to the APNIC Whois Database as
Comment:        part of the ERX (Early Registration Transfer) project.
Comment:        For details, refer to the APNIC Whois Database via
Comment:        WHOIS.APNIC.NET or http://wq.apnic.net/apnic-bin/whois.pl
Comment:        
Comment:        ** IMPORTANT NOTE: APNIC is the Regional Internet Registry
Comment:        for the Asia Pacific region.  APNIC does not operate networks
Comment:        using this IP address range and is not able to investigate
Comment:        spam or abuse reports relating to these addresses.  For more
Comment:        help, refer to http://www.apnic.net/apnic-info/whois_search2/abuse-and-spamming
Ref:            https://rdap.arin.net/registry/ip/138.44.0.0

ResourceLink:  https://apps.db.ripe.net/db-web-ui/query
ResourceLink:  whois.apnic.net


OrgName:        Asia Pacific Network Information Centre
OrgId:          APNIC
Address:        PO Box 3646
City:           South Brisbane
StateProv:      QLD
PostalCode:     4101
Country:        AU
RegDate:        
Updated:        2012-01-24
Ref:            https://rdap.arin.net/registry/entity/APNIC

ReferralServer:  whois://whois.apnic.net
ResourceLink:  https://apps.db.ripe.net/db-web-ui/query

OrgAbuseHandle: AWC12-ARIN
OrgAbuseName:   APNIC Whois Contact
OrgAbusePhone:  +61 7 3858 3188 
OrgAbuseEmail:  search-apnic-not-arin@apnic.net
OrgAbuseRef:    https://rdap.arin.net/registry/entity/AWC12-ARIN

OrgTechHandle: AWC12-ARIN
OrgTechName:   APNIC Whois Contact
OrgTechPhone:  +61 7 3858 3188 
OrgTechEmail:  search-apnic-not-arin@apnic.net
OrgTechRef:    https://rdap.arin.net/registry/entity/AWC12-ARIN


#
# ARIN WHOIS data and services are subject to the Terms of Use
# available at: https://www.arin.net/resources/registry/whois/tou/
#
# If you see inaccuracies in the results, please report at
# https://www.arin.net/resources/registry/whois/inaccuracy_reporting/
#
# Copyright 1997-2025, American Registry for Internet Numbers, Ltd.
#



Found a referral to whois.apnic.net.

% [whois.apnic.net]
% Whois data copyright terms    http://www.apnic.net/db/dbcopyright.html

% Information related to '138.44.0.0 - 138.44.255.255'

% Abuse contact for '138.44.0.0 - 138.44.255.255' is 'abuse@aarnet.edu.au'

inetnum:        138.44.0.0 - 138.44.255.255
netname:        AARNET
descr:          Australian Academic and Research Network
descr:          Building 9
descr:          Banks Street
country:        AU
org:            ORG-AAAR1-AP
admin-c:        SM6-AP
tech-c:         ANOC-AP
abuse-c:        AA1638-AP
status:         ALLOCATED PORTABLE
remarks:        -+-+-+-+-+-+-+-+-+-+-+-++-+-+-+-+-+-+-+-+-+-+-+-+-+-+
remarks:        This object can only be updated by APNIC hostmasters.
remarks:        To update this object, please contact APNIC
remarks:        hostmasters and include your organisation's account
remarks:        name in the subject line.
remarks:        -+-+-+-+-+-+-+-+-+-+-+-++-+-+-+-+-+-+-+-+-+-+-+-+-+-+
notify:         irrcontact@aarnet.edu.au
mnt-by:         APNIC-HM
mnt-lower:      MAINT-AARNET-AP
mnt-routes:     MAINT-AARNET-AP
mnt-irt:        IRT-AARNET-AU
last-modified:  2020-06-22T05:22:11Z
source:         APNIC

irt:            IRT-AARNET-AU
address:        AARNet Pty Ltd
e-mail:         abuse@aarnet.edu.au
abuse-mailbox:  abuse@aarnet.edu.au
admin-c:        SM6-AP
tech-c:         ANOC-AP
auth:           # Filtered
remarks:        abuse@aarnet.edu.au was validated on 2025-04-03
mnt-by:         MAINT-AARNET-AP
last-modified:  2025-04-03T23:08:53Z
source:         APNIC

organisation:   ORG-AAAR1-AP
org-name:       Australian Academic and Research Network
org-type:       LIR
country:        AU
address:        Building 9
address:        Banks Street
phone:          +61-2-6222-3530
fax-no:         +61-2-6222-3535
e-mail:         irrcontact@aarnet.edu.au
mnt-ref:        APNIC-HM
mnt-by:         APNIC-HM
last-modified:  2023-09-05T02:14:44Z
source:         APNIC

role:           ABUSE AARNETAU
country:        ZZ
address:        AARNet Pty Ltd
phone:          +000000000
e-mail:         abuse@aarnet.edu.au
admin-c:        SM6-AP
tech-c:         ANOC-AP
nic-hdl:        AA1638-AP
remarks:        Generated from irt object IRT-AARNET-AU
remarks:        abuse@aarnet.edu.au was validated on 2025-04-03
abuse-mailbox:  abuse@aarnet.edu.au
mnt-by:         APNIC-ABUSE
last-modified:  2025-04-03T23:09:25Z
source:         APNIC

role:           AARNet Network Operations Centre
remarks:
remarks:
remarks:
remarks:        Send abuse reports to abuse@aarnet.edu.au
remarks:        Please include timestamps and offset to UTC in logs
remarks:        Peering requests to peering@aarnet.edu.au
remarks:
address:        AARNet Pty Ltd
address:        GPO Box 1559
address:        Canberra
address:        ACT  2601
country:        AU
phone:          +61 1300 275 662
phone:          +61 2 6222 3555
e-mail:         noc@aarnet.edu.au
admin-c:        ANOC-AP
tech-c:         ANOC-AP
nic-hdl:        ANOC-AP
mnt-by:         MAINT-AARNET-AP
last-modified:  2020-12-02T07:35:01Z
source:         APNIC

person:         Steve Maddocks
remarks:        Director Operations
address:        AARNet Pty Ltd
address:        26 Dick Perry Avenue
address:        Kensington
address:        Perth
address:        WA  6151
country:        AU
phone:          +61-8-9289-2210
fax-no:         +61-2-6222-7509
e-mail:         steve.maddocks@aarnet.edu.au
nic-hdl:        SM6-AP
mnt-by:         MAINT-AARNET-AP
last-modified:  2011-02-01T08:37:06Z
source:         APNIC

% Information related to '138.44.18.0/24AS7575'

route:          138.44.18.0/24
origin:         AS7575
descr:          Australian Academic and Research Network
                Building 9
                Banks Street
mnt-by:         MAINT-AARNET-AP
last-modified:  2019-04-03T03:55:59Z
source:         APNIC

% This query was served by the APNIC Whois Service version 1.88.34 (WHOIS-AU4)

```

![alt text](image-18.png)
![alt text](image-19.png)
![alt text](image-20.png)

3. Several servers are distributed worldwide to provide a web interface from which you can perform a traceroute to any other host on the Internet. Here are two examples: (i) http://lg.nexlinx.net.pk/ and (ii) www.as13030.net/traceroute.php .
   1. Run a traceroute from both these servers towards your machine and in the reverse direction (from your machine to these servers - do not include the full URL while doing this, e.g. just " lg.nexlinx.net.pk ". You may also try other traceroute servers from the list at www.traceroute.org . What are the IP addresses of the two servers that you have chosen?
      - Server 1: lg.nexlinx.net.pk (202.59.80.52); Server 2: www.as13030.net (213.144.137.198)
   2. Does the reverse path go through the same routers as the forward path?
      - No
   3. If you observe common routers between the forward and the reverse path, do you also observe the same IP addresses? Why or why not?
      - There are some common routers between the forward and reverse paths. Some also have the same IP addresses. These may be edges such as ISP, IXP or content provider routers. The IP may be the same due to static routing, optimal routing, or only having 1 router.

![alt text](image-7.png)
![alt text](image-8.png)

## Exercise 4

### uq.edu.au:

![alt text](image-22.png)
![alt text](image-23.png)

- Distance from UNSW: ~732km
- Min RTT: 16.537ms
- Propogation Delay: 732000 / (3*10^8) ~ 2.44ms
- Ratio Min RTT to Propogation Delay: 6.77

### lancaster.ac.uk:

![alt text](image-24.png)
![alt text](image-25.png)

- Distance from UNSW: ~16444km
- Min RTT: 268.774ms
- Propogation Delay: 16444000 / (3*10^8) ~ 54.81ms
- Ratio Min RTT to Propogation Delay: 4.90

### upd.edu.ph:

![alt text](image-26.png)
![alt text](image-27.png)

- Distance from UNSW: ~5787km
- Min RTT: 140.797ms
- Propogation Delay: 5787000 / (3*10^8) ~ 19.29ms
- Ratio Min RTT to Propogation Delay: 7.30

### Distance vs Ratio
![alt text](image-21.png)

3. Can you think of at least two reasons why the y-axis values you plot are greater than 2?
   - Transmission speed isn't actually speed of light.
   - Network congestion may cause queueing delays.
   - Inefficient routing may also increase RTT.

4. Is the delay to the destinations constant, or does it vary over time? Explain why.
   - The delay is fairly consistent, however does vary over time. This may be dependent on fluctuations in the network conditions i.e. network congestion, different routing, variation in processing times at each hop etc.

5. The measured delay (i.e., the delay you can see in the graphs) comprises propagation, transmission, processing, and queuing delays. Which of these delays depend on the packet size and which do not?
   - Dependent: Transmission (inversely), Queuing
   - Independent: Propogation, Processing (typically)