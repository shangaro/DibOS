## ADDED Requirements

### Requirement: virtio-net driver
The kernel SHALL discover a virtio network device, obtain its MAC address, and send and receive Ethernet frames.

#### Scenario: Frame round-trip
- **WHEN** the kernel transmits a frame
- **THEN** QEMU observes it, and an inbound frame is delivered to the stack

### Requirement: Link and address resolution
The stack SHALL answer and issue ARP requests and cache resolved addresses with expiry.

#### Scenario: ARP reply
- **WHEN** a peer asks for DibOS's IPv4 address
- **THEN** DibOS replies with its MAC address

### Requirement: IPv4 and ICMP
The stack SHALL validate IPv4 headers and checksums, drop malformed packets, and answer ICMP echo requests.

#### Scenario: Ping
- **WHEN** a peer sends an ICMP echo request to DibOS
- **THEN** DibOS returns a matching echo reply

#### Scenario: Bad checksum
- **WHEN** a packet arrives with an invalid header checksum
- **THEN** it is dropped and counted

### Requirement: UDP
The stack SHALL send and receive UDP datagrams with checksums and port demultiplexing.

#### Scenario: Echo
- **WHEN** a datagram arrives on a bound port
- **THEN** it is delivered to that port's receiver; one to an unbound port yields ICMP port unreachable

### Requirement: TCP
The stack SHALL implement TCP as a state machine with three-way handshake, retransmission, sliding-window flow control and congestion control, and orderly close.

#### Scenario: Connection lifecycle
- **WHEN** a client connects, exchanges data and closes
- **THEN** both ends pass through the standard states and release their resources

#### Scenario: Packet loss
- **WHEN** a segment is dropped in transit
- **THEN** it is retransmitted and the stream is delivered intact and in order

### Requirement: Network byte order
All multi-byte protocol fields SHALL be encoded in network byte order.

#### Scenario: Interop
- **WHEN** DibOS talks to the host's stack
- **THEN** headers parse correctly on both sides
