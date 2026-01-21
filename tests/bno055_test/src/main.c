#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("BNO055 Sensor Test\n");
    
    // Get the sensor device
    const struct device *bno055 = DEVICE_DT_GET(DT_NODELABEL(bno055));
    
    if (!device_is_ready(bno055)) {
        printk("ERROR: BNO055 device not ready\n");
        return -1;
    }
    
    printk("BNO055 device ready!\n");
    
    // Set operating mode to NDOF (9-axis fusion mode)
    struct sensor_value mode_val;
    mode_val.val1 = 7;  // operating mode
    mode_val.val2 = 0;
    
    int ret = sensor_attr_set(bno055, SENSOR_CHAN_ALL, 
                              SENSOR_ATTR_CONFIGURATION, &mode_val);
    if (ret < 0) {
        printk("Failed to set mode: %d\n", ret);
        return -1;
    }
    
    // Give sensor time to switch modes and calibrate
    k_sleep(K_MSEC(1000));
    
    printk("Starting sensor readings...\n");
    
    while (1) {
        struct sensor_value accel[3];
        struct sensor_value gyro[3];
        
        // Fetch new sample
        ret = sensor_sample_fetch(bno055);
        if (ret < 0) {
            printk("Failed to fetch sample: %d\n", ret);
            k_sleep(K_MSEC(1000));
            continue;
        }
        
        // Get acceleration data
        ret = sensor_channel_get(bno055, SENSOR_CHAN_ACCEL_XYZ, accel);
        if (ret == 0) {
            printk("Accel: X=%d.%06d, Y=%d.%06d, Z=%d.%06d m/s²\n",
                   accel[0].val1, accel[0].val2,
                   accel[1].val1, accel[1].val2,
                   accel[2].val1, accel[2].val2);
        } else {
            printk("Failed to get accel: %d\n", ret);
        }
        
        // Get gyroscope data
        ret = sensor_channel_get(bno055, SENSOR_CHAN_GYRO_XYZ, gyro);
        if (ret == 0) {
            printk("Gyro: X=%d.%06d, Y=%d.%06d, Z=%d.%06d rad/s\n",
                   gyro[0].val1, gyro[0].val2,
                   gyro[1].val1, gyro[1].val2,
                   gyro[2].val1, gyro[2].val2);
        } else {
            printk("Failed to get gyro: %d\n", ret);
        }
        
        printk("\n");
        k_sleep(K_MSEC(500));
    }
    
    return 0;
}