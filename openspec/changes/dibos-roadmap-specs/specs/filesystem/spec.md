## ADDED Requirements

### Requirement: Virtual filesystem layer
The kernel SHALL expose one path namespace and file operations (open, read, write, close, seek, readdir, stat, mkdir, unlink) through a VFS that dispatches to mounted filesystems.

#### Scenario: Two filesystems mounted
- **WHEN** a FAT32 volume and a `dibfs` volume are mounted at different paths
- **THEN** the same file API reads from both

#### Scenario: Path errors
- **WHEN** a path component does not exist or a non-directory is traversed
- **THEN** open fails with a distinct error

### Requirement: FAT32 read support
The kernel SHALL read files and directories, including long file names, from a FAT32 volume.

#### Scenario: Known image
- **WHEN** a prepared FAT32 image holding a known file is mounted
- **THEN** reading it returns exactly the known bytes

### Requirement: dibfs persistence
`dibfs` SHALL have an on-disk superblock, inode table and allocation bitmap, and SHALL preserve file contents across a clean reboot.

#### Scenario: Reboot round-trip
- **WHEN** a file is created, written, closed and the VM rebooted
- **THEN** reopening it returns byte-identical contents

### Requirement: Crash recovery
`fsck` SHALL detect and repair inconsistencies left by an abrupt power loss.

#### Scenario: Kill mid-write
- **WHEN** QEMU is killed during a write and the disk is later checked
- **THEN** `fsck` reports the inconsistency, repairs it, and the volume mounts with no cross-linked or leaked blocks

### Requirement: Durability call
`fsync` SHALL not return until the file's data and metadata are on the device.

#### Scenario: Fsync then kill
- **WHEN** a file is written, `fsync` returns, and QEMU is killed immediately
- **THEN** the data is present after the next boot
