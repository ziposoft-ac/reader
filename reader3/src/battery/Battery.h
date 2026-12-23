//
// Created by ac on 7/15/26.
//

#ifndef ZIPOSOFT_BATTERY_H
#define ZIPOSOFT_BATTERY_H
#include "pch.h"
#include "../util/timers.h"


class I2cBus;




class BattAdc {
    friend z_factory_t<BattAdc>;
protected:

    bool _debug=false;

    I2cBus* _i2c =0;
    U8 _slave_address = 0x40;

    U16 read_reg(U16 reg);
    z_status write_reg(U16 reg,U16 data);

public:
    virtual double get_batt_current(double shunt)  { return 0; }
    virtual double get_batt_volt()     { return 0; }
    virtual double get_input_current(double shunt) { return 0; }
    virtual double get_input_volt()    { return 0; }
    virtual z_status init();
    z_status dump();

};
class BattAdc3221 : public  BattAdc {
public:

    double get_batt_current(double shunt) override;
    double get_batt_volt() override;
    double get_input_current(double shunt) override;
    double get_input_volt() override;
    virtual z_status init();
    virtual ~BattAdc3221(){}

};
class BattAdcDummy : public  BattAdc {
public:
    virtual z_status init() {
        printf("Using BattAdcDummy\n");
        return zs_ok;
    }

    double get_batt_current(double shunt) override { return 1+(double)(random()%100)/100;}
    double get_batt_volt() override { return 12+(double)(random()%100)/100;}
    double get_input_current(double shunt) override { return 2+(double)(random()%100)/100;}
    double get_input_volt() override { return 13+(double)(random()%100)/100;}
    virtual ~BattAdcDummy(){}

};
class BattAdc226 : public  BattAdc {
public:

    double get_batt_current(double shunt) override;
    double get_batt_volt() override;
    z_status init() override;

    virtual ~BattAdc226(){}
};


enum BatteryChargeStatus {
    batt_charge_status_invalid,
    batt_charge_status_charging,
    batt_charge_status_discharging,
    batt_charge_status_charged,
} ;
class Battery {
    friend z_factory_t<Battery>;

    double _batt_volt=0;
    double _input_volt=0;
    double _batt_current=0;
    double _input_current=0;
    double _batt_current_prev=0;

    BatteryChargeStatus _status=batt_charge_status_invalid;

    BattAdc* _adc=0;
    bool _init=false;
    Timer* _timer=0;
    virtual int timer_callback(void*);

    bool _debug=false;
    int _poll_interval=5000;


public:
    double _shunt_battery=0.008831f;
    double _shunt_input=0.009058f;
    bool _invert_charge_current=false;

    z_status init();
    z_status shutdown();
    z_status start();
    z_status read();
    z_status stop();
    z_status dump();
    z_status json_get(z_json_stream &js);
    virtual ~Battery() {
        if (_adc)
            delete _adc;
    }
};



#endif //ZIPOSOFT_BATTERY_H
