#include "gpio_control.h"

LedControl::LedControl(const char* chipName, unsigned int lineOffset) {
    isInitialized = false;
    
    // open the GPIO Chip
    chip_fd = open(chipName, O_RDWR);
    if (chip_fd < 0) {
        std::cerr << "Failed to open " << chipName << std::endl;
        return;
    }

    memset(&req, 0, sizeof(req));
    req.lineoffsets[0] = lineOffset; // GPIO line's no. on chip
    req.flags = GPIOHANDLE_REQUEST_OUTPUT;
    req.default_values[0] = 0; // initialize with zero (OFF)
    strcpy(req.consumer_label, "led_control");
    req.lines = 1;

    // request kernel for GPIO line
    if (ioctl(chip_fd, GPIO_GET_LINEHANDLE_IOCTL, &req) < 0) {
        std::cerr << "Failed to request GPIO line " << lineOffset << std::endl;
        close(chip_fd);
        return;
    }

    isInitialized = true;
}

LedControl::~LedControl() {
    if (isInitialized) {
        setValue(0); // turn off led before exit
        close(req.fd); // turn off the line
        close(chip_fd); // turn off the chip
    }
}

void LedControl::setValue(int value) {
    if (!isInitialized) return;
    
    struct gpiohandle_data data;
    data.values[0] = value;
    ioctl(req.fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data);
}

void LedControl::blink(int times) {
    if (!isInitialized) {
        std::cerr << "LED not initialized." << std::endl;
        return;
    }

    std::cout << "Blinking LED " << times << " times using ioctl..." << std::endl;
    for (int i = 0; i < times; i++) {
        setValue(1); // ON
        usleep(300000); // 0.3s
        setValue(0); // OFF
        usleep(300000); // 0.3s
    }
}
