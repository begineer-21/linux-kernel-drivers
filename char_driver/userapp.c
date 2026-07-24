#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int fd;
    char message[] = "Hello from user space!";

    fd = open("/dev/mychardev", O_WRONLY);
    if(fd < 0) {
        printf("Failed to open device\n");
        return -1;
    }

    printf("Device opened successfully\n");

    write(fd, message, strlen(message));
    printf("Message written to kernel\n");

    close(fd);
    printf("Device closed\n");

    return 0;
}
