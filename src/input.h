#ifndef INPUT_H
#define INPUT_H


#include <3ds.h>


void input_init(void);
void input_update(void);
bool input_get_exit(void);


// query functions used by UI/world
bool input_place_pressed(void);
bool input_break_pressed(void);


#endif // INPUT_H