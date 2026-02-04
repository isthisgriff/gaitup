#include "bno055_sensor.h"
#include <zephyr/sys/printk.h>

// BNO055 custom sensor channels
#define BNO055_SENSOR_CHAN_EULER_Y  (SENSOR_CHAN_PRIV_START + 4)
#define BNO055_SENSOR_CHAN_EULER_R  (SENSOR_CHAN_PRIV_START + 5)
#define BNO055_SENSOR_CHAN_EULER_P  (SENSOR_CHAN_PRIV_START + 6)

int bno055_sensor_init(bno055_sensor_t *sensor, const struct device *dev, const char *name)
{
    if (!device_is_ready(dev)) {
        printk("ERROR: %s not ready\n", name);
        return -1;
    }
    
    sensor->dev = dev;
    sensor->name = name;
    
    // Set to IMU mode (mode 8)
    struct sensor_value mode_val = { .val1 = 8, .val2 = 0 };
    int ret = sensor_attr_set(dev, SENSOR_CHAN_ALL, SENSOR_ATTR_CONFIGURATION, &mode_val);
    if (ret < 0) {
        printk("ERROR: %s failed to set mode: %d\n", name, ret);
        return ret;
    }
    
    printk("%s initialized (IMU mode)\n", name);
    return 0;
}

int bno055_sensor_read(bno055_sensor_t *sensor)
{

    // Check calibration status
    struct sensor_value calib_status;
    int ret_calib = sensor_attr_get(sensor->dev, SENSOR_CHAN_ALL, 
                                 SENSOR_ATTR_CALIBRATION, &calib_status);
    if (ret_calib == 0) {
        printk("%s Calibration: System=%d Gyro=%d Accel=%d Mag=%d\n",
           sensor->name,
           (calib_status.val1 >> 6) & 0x03,  // System
           (calib_status.val1 >> 4) & 0x03,  // Gyro
           (calib_status.val1 >> 2) & 0x03,  // Accel
           (calib_status.val1 >> 0) & 0x03); // Mag
}
    int ret = sensor_sample_fetch(sensor->dev);
    if (ret < 0) {
        return ret;
    }
    
    struct sensor_value euler_yaw, euler_roll, euler_pitch;
    struct sensor_value accel[3], gyro[3];
    
    // Get Euler angles
    sensor_channel_get(sensor->dev, (enum sensor_channel)BNO055_SENSOR_CHAN_EULER_Y, &euler_yaw);
    sensor_channel_get(sensor->dev, (enum sensor_channel)BNO055_SENSOR_CHAN_EULER_R, &euler_roll);
    sensor_channel_get(sensor->dev, (enum sensor_channel)BNO055_SENSOR_CHAN_EULER_P, &euler_pitch);
    
    // Get raw sensor data
    sensor_channel_get(sensor->dev, SENSOR_CHAN_ACCEL_XYZ, accel);
    sensor_channel_get(sensor->dev, SENSOR_CHAN_GYRO_XYZ, gyro);
    
    // Convert to floats and store (Euler angles are normalized 0.0-1.0, convert to degrees)
    sensor->data.yaw = sensor_value_to_float(&euler_yaw) * 360.0f;
    sensor->data.roll = sensor_value_to_float(&euler_roll) * 360.0f;
    sensor->data.pitch = sensor_value_to_float(&euler_pitch) * 360.0f;
    
    sensor->data.accel_x = sensor_value_to_float(&accel[0]);
    sensor->data.accel_y = sensor_value_to_float(&accel[1]);
    sensor->data.accel_z = sensor_value_to_float(&accel[2]);
    
    sensor->data.gyro_x = sensor_value_to_float(&gyro[0]);
    sensor->data.gyro_y = sensor_value_to_float(&gyro[1]);
    sensor->data.gyro_z = sensor_value_to_float(&gyro[2]);
    
    return 0;
}

void bno055_sensor_print_csv_header(void)
{
    printk("timestamp_ms,sensor,yaw,roll,pitch,accel_x,accel_y,accel_z,gyro_x,gyro_y,gyro_z\n");
}

void bno055_sensor_print_csv(const char *prefix, const bno055_sensor_t *sensor)
{
    printk("%u,%s,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f\n",
           k_uptime_get_32(),
           prefix,
           sensor->data.yaw,
           sensor->data.roll,
           sensor->data.pitch,
           sensor->data.accel_x,
           sensor->data.accel_y,
           sensor->data.accel_z,
           sensor->data.gyro_x,
           sensor->data.gyro_y,
           sensor->data.gyro_z);
}