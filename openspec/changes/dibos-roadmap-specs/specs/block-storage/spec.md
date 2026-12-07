## ADDED Requirements

### Requirement: virtio-blk driver
The kernel SHALL discover a virtio block device on the PCI bus and read and write sectors by queueing requests and completing them on interrupt.

#### Scenario: Sector round-trip
- **WHEN** a sector is written and read back
- **THEN** the contents are identical

#### Scenario: No device
- **WHEN** QEMU is started without a block device
- **THEN** storage initialization reports "no disk" and boot continues

### Requirement: Block cache
Block reads and writes SHALL go through a cache with write-back and explicit flush.

#### Scenario: Cache hit
- **WHEN** the same block is read twice
- **THEN** only one device read is issued

#### Scenario: Flush
- **WHEN** flush is called
- **THEN** every dirty block has reached the device before it returns
