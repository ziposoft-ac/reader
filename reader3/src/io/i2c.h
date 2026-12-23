//
// Created by ac on 7/15/26.
//

#ifndef ZIPOSOFT_I2C_H
#define ZIPOSOFT_I2C_H

#include "pch.h"


class I2cBus {
    //  file descriptor used to talk to the I2C bus:
    int _i2c_fd =0;
    int _busnum =0;
public:
    z_status open(int busnum);
    z_status close();
    z_status read_word(int addr,int reg,U16* pword);
    z_status dump_word(int addr,int reg);
    z_status write_word(int addr,int reg,int data);
    virtual ~I2cBus() {
        close();
    }


};
class I2c {
    // Global file descriptor used to talk to the I2C bus:

    bool _init=false;
public:

	z_obj_vector<I2cBus> _buses;
    z_status init();
    I2cBus* find_device(U8 address,U16 man_id,U16 dev_id);



};
extern I2c gI2C;

#endif //ZIPOSOFT_I2C_H
