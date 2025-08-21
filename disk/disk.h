#ifndef ONYXFS_DISK_H
#define ONYXFS_DISK_H

#include <stdbool.h>

#define DISK_SIZE (64 * 1024 * 1024) // all disks are the same size -> 64 MB

int mountDisk(const char *diskName); // returns a disk descriptor on success that is >= 0 or -1 on error

void unmountDisk(int diskDescriptor);

bool createDisk(const char *name);

#endif // ONYXFS_DISK_H
