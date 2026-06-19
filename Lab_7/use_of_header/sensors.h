


extern volatile uint8_t echo_timer_state;
extern volatile uint16_t start;
extern volatile uint16_t end;
extern volatile uint16_t echo_time;




void temp_sensor_init();
void temp_sensor_main();


void motion_sensor_main();
void motion_sensor_init(void);


void timer1_init();
void sonar_sensor_init(void);
void sonar_sensor_main();


//void activity_measurer_init();
//void activity_measurer_main();