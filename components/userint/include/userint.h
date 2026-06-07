#define DATA_SEND_INDICATOR_GPIO 18

#define LED1 15
#define LED2 2
#define LED3 4
#define LED4 5
#define LED5 18

void setupUserInterfacePins(void);
void testLEDStrip(void);
void setLEDStrip(int v0, int v1, int v2, int v3, int v4);