#Virtmount is now vdloop kernel module and userspace tools
Our long journey for having a virtual backend thin but not sparsed, and a loop-like system to use-it has come to a real start.

Yes, there is libguestfs, but is not the same.

### qemu-code

Reference and extracted QEMU block/image-format code (e.g., QCOW2, VDI, VMDK, VHDX) for integration into `kernel-vdloop-module`.

### virtualbox-extra-code
Extra code for vdi from virtualbox

###duckdb
Syntecthic code reference from virtualbox and qemu as duckdb database
