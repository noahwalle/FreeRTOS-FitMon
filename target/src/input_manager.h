/*
 * input_manager.h
 * Created on: 1/04/2022
 * Author: Daniel Rabbidge
 *
 * Modified by Mark Day, Nicholas Dewhurst, Noah Walle
 * ENCE464 2025
 */

#ifndef INPUT_MANAGER_H_
#define INPUT_MANAGER_H_

#include <stdbool.h>

void btnInit(void);
void buttonTask(void *arg);
void btnUpdateStateTask(void *arg);
void switchUpdateTask(void *arg);
void switchStateUpdateTask(void *arg);
void resetTask(void* arg);
void setSwitchStatus(bool status);
bool getSwitchStatus(void);
void setDebugMode(bool mode);
bool getDebugMode(void);

#endif /* INPUT_MANAGER_H_ */
