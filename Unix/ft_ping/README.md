# ft_ping

## Pseudo code
- (OK) Parse arg -> flags, value and ipv4 -> store in a config struct
- (OK) Resolve DNS to IP with getaddrinfo()-> parse IP valid
- (OK) Open RAW socket
- (OK) Set up interval with SIGALRM and setitimer()
- (OK) Set up Ctrl C SIG
- Loop
    - (OK) Craft ICMP packet
    - (OK) Send with sendto()
    - (OK) Receive reply with recvfrom()
    - (OK) Extract the reply for stats
    - (OK) Save and compute stats
    - (OK) Print the ping
    - (OK) Update tally
- (OK) Interupt SIG received -> print tally

## ICMP Anatomy

```
[icmp header                           ]-[payload]
[type]-[code]-[checksum]-[id]-[sequence]-[payload]
[1b  ]-[1b  ]-[2 bytes ]-[2b]-[2 bytes ]-[n bytes]
```

## Resources
- [About Ping](https://en.wikipedia.org/wiki/Ping_(networking_utility))
- [inetutils ping](https://manpages.debian.org/stretch/inetutils-ping/ping.1.en.html)
- [ICMP type](https://www.iana.org/assignments/icmp-parameters)
- [Checksum](https://www.rfc-editor.org/info/rfc1071/)
- [stddev](https://www.baeldung.com/linux/ping-mdev-stats)
