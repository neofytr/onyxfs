#include "disk.h"

#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#define MAX_DISKS (64)
int currDiskDevNum = 0;
int diskToFd[MAX_DISKS + 3]; // gives the underlying UNIX file descriptor for a disk device
// 0 means that there is no such disk device

bool diskRead(int diskDescriptor, void *buf) {
    if (!buf)
        return false;

    if (!diskToFd[diskDescriptor])
        return false;
}

int mountDisk(const char *diskName) {
    if (!diskName) {
        fprintf(stderr, "Error mounting disk -> NULL disk name provided!\n");
        return -1;
    }

    const int fd = open(diskName, O_RDWR);
    if (fd == -1) {
        fprintf(stderr, "Error mounting disk image %s -> %s\n", diskName, strerror(errno));
        return -1;
    }

    diskToFd[currDiskDevNum] = fd;
    return currDiskDevNum++;
}

void unmountDisk(int diskDescriptor) {
    if (diskDescriptor >= 64 || diskDescriptor < 0) {
        fprintf(stderr, "Error unmounting -> Invalid disk descriptor %d\n", diskDescriptor);
        return;
    }

    if (!diskToFd[diskDescriptor]) {
        fprintf(stderr, "Error unmounting disk %d -> Disk not mounted\n", diskDescriptor);
        return;
    }

    close(diskToFd[diskDescriptor]);
    diskToFd[diskDescriptor] = 0;
}

bool createDisk(const char *name) {
    if (!name) {
        fprintf(stderr, "Error creating disk image -> Null disk name provided!\n");
        return false;
    }
    const int fd = open(name, O_CREAT | O_EXCL | O_WRONLY, S_IRWXU);
    // this will return an error if the file already exists
    // give all permissions to the file creator and no one else
    if (fd == -1) {
        fprintf(stdout, "Error creating disk image %s -> %s\n", name, strerror(errno));
        return false;
    }
    close(fd);
    return true;
}
