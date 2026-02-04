#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "bno055_sensor.h"

int main(void)
{
    printk("\n=== Dual BNO055 Sensor Monitor ===\n\n");
    
    // Initialize both sensors
    bno055_sensor_t sensor_left;
    bno055_sensor_t sensor_right;
    
    const struct device *dev_left = DEVICE_DT_GET(DT_NODELABEL(sensor_l));
    const struct device *dev_right = DEVICE_DT_GET(DT_NODELABEL(sensor_r));
    
    if (bno055_sensor_init(&sensor_left, dev_left, "Sensor_L") < 0) {
        printk("ERROR: Failed to initialize left sensor\n");
        return -1;
    }
    
    if (bno055_sensor_init(&sensor_right, dev_right, "Sensor_R") < 0) {
        printk("ERROR: Failed to initialize right sensor\n");
        // Continue anyway to test left sensor alone
    }
    
    k_sleep(K_MSEC(1000));
    
    printk("Both sensors initialized successfully\n");
    
    uint32_t sample_count = 0;
    
    // Main monitoring loop
    while (1) {
        printk("\n--- Sample %u ---\n", sample_count);
        
        int ret_l = bno055_sensor_read(&sensor_left);       
        int ret_r = bno055_sensor_read(&sensor_right);
        
        // Print left sensor data
        if (ret_l == 0) {
            printk("[LEFT]  Euler: Y=%.2f R=%.2f P=%.2f\n", 
                   (double)sensor_left.data.yaw, 
                   (double)sensor_left.data.roll, 
                   (double)sensor_left.data.pitch);
            // printk("        Accel: X=%.2f Y=%.2f Z=%.2f\n",
            //        (double)sensor_left.data.accel_x,
            //        (double)sensor_left.data.accel_y,
            //        (double)sensor_left.data.accel_z);
            // printk("        Gyro:  X=%.2f Y=%.2f Z=%.2f\n",
            //        (double)sensor_left.data.gyro_x,
            //        (double)sensor_left.data.gyro_y,
            //        (double)sensor_left.data.gyro_z);
        } else {
            printk("[LEFT]  *** Read failed (err: %d) ***\n", ret_l);
        }
        
        // Print right sensor data
        if (ret_r == 0) {
            printk("[RIGHT] Euler: Y=%.2f R=%.2f P=%.2f\n",
                   (double)sensor_right.data.yaw,
                   (double)sensor_right.data.roll,
                   (double)sensor_right.data.pitch);
            // printk("        Accel: X=%.2f Y=%.2f Z=%.2f\n",
            //        (double)sensor_right.data.accel_x,
            //        (double)sensor_right.data.accel_y,
            //        (double)sensor_right.data.accel_z);
            // printk("        Gyro:  X=%.2f Y=%.2f Z=%.2f\n",
            //        (double)sensor_right.data.gyro_x,
            //        (double)sensor_right.data.gyro_y,
            //        (double)sensor_right.data.gyro_z);
        } else {
            printk("[RIGHT] *** Read failed (err: %d) ***\n", ret_r);
        }
        
        sample_count++;
        printk("Sleeping...\n");
        k_sleep(K_MSEC(500));  // Slower for easier debugging
    }
    
    return 0;
}