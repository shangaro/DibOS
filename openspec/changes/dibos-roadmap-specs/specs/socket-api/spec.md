## ADDED Requirements

### Requirement: Socket system calls
Userspace SHALL access the network through socket, bind, listen, accept, connect, send, recv and close, with sockets represented as file descriptors.

#### Scenario: Server accepts
- **WHEN** a userspace program listens on TCP port 80 and a client connects
- **THEN** `accept` returns a new descriptor usable with `read` and `write`

#### Scenario: Port in use
- **WHEN** a second socket binds a port already bound
- **THEN** bind fails with an error

### Requirement: HTTP served from userland
A userspace DibOS program SHALL serve an HTTP response over TCP.

#### Scenario: curl from the host
- **WHEN** the host runs `curl` against the forwarded port
- **THEN** it receives a valid HTTP response with the page body
