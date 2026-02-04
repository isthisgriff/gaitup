#ifndef BNO055_SENSOR_H
#define BNO055_SENSOR_H

#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>

// Sensor data structure
typedef struct {
    float yaw;
    float roll;
    float pitch;
    float accel_x;
    float accel_y;
    float accel_z;
    float gyro_x;
    float gyro_y;
    float gyro_z;
} bno055_data_t;

// Sensor instance structure
typedef struct {
    const struct device *dev;
    const char *name;
    bno055_data_t data;
} bno055_sensor_t;

// Function prototypes
int bno055_sensor_init(bno055_sensor_t *sensor, const struct device *dev, const char *name);
int bno055_sensor_read(bno055_sensor_t *sensor);
void bno055_sensor_print_csv_header(void);
void bno055_sensor_print_csv(const char *prefix, const bno055_sensor_t *sensor);

#endif // BNO055_SENSOR_H