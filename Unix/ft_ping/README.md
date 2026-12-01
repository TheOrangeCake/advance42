# ft_ping

## Pseudo code
- Parse arg -> flags, value and ipv4 -> store in a config struct
- Resolve DNS to IP with getaddrinfo()-> parse IP valid
- Open RAW socket
- Set up interval with SIGALRM and alarm()
- Set up Ctrl C SIG
- Loop
    - Craft ICMP packet
    - Send with sendto()
    - Receive reply with recvfrom()
    - Extract the reply for stats
    - Save and compute stats
    - Print the ping
- Interupt SIG received -> print stats
