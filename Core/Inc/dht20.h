#ifndef INC_DHT20_H_
#define INC_DHT20_H_

#include "main.h"

extern float dht20_temp;
extern float dht20_humi;

void DHT20_Init(void);
void DHT20_Read(void);

#endif /* INC_DHT20_H_ */
