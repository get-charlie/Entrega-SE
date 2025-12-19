#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include <stdint.h>
#include "lamp_conf.h"

void get_lamp_conf(LampConf *conf);

void set_lamp_conf(const LampConf *conf);

#endif
