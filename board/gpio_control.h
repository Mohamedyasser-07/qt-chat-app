#ifndef GPIO_CONTROL_H
#define GPIO_CONTROL_H

#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/gpio.h>
#include <cstring>

class LedControl {
public:
    LedControl(const char* chipName, unsigned int lineOffset);
    ~LedControl();
    void blink(int times);

private:
    int chip_fd;
    struct gpiohandle_request req;
    bool isInitialized;
    void setValue(int value);
};

#endif
