#ifndef __APP_HARD_DRV_H_
#define __APP_HARD_DRV_H_ 1

#ifndef WINNT

#define R1_LED_BASE_ADDR (M_GPIO_LED1_BASE_ADDR)
#define R1_LED_PIN       (M_GPIO_LED1_PIN)
#define R1_LED_DIR       (M_GPIO_LED1_DIR)
#define R1_LED_TRIG_TYPE (GPIO_TRIG_TYPE_NONE)

#endif

void   run_led_toggle(void);
int8   OpticalModuleReadRtInfo(uint8 Road_ID, uint8 Item_ID, float32 *val_float);
int8   Read_Equ_Info(uint8 Item_ID, float32 *p_val_float);
uint32 Get_cpu_PmuReadCntr(void);

#endif