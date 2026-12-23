//
// Created by ac on 7/15/26.
//

#include "Battery.h"
#include "io/i2c.h"
#include "io/gpio.h"
#include "io/BeepPwm.h"


ZMETA(BattAdc) {
    ZACT(init);
    ZACT(dump);
    ZPROP(_debug);

};
ZMETA(BattAdc3221) {
    ZBASE(BattAdc);

}
ZMETA(BattAdc226) {
    ZBASE(BattAdc);

}

ZMETA(BattAdcDummy) {
    ZBASE(BattAdc);

}


constexpr U16 INA3221_RESET = 0x8000;
constexpr U16 INA3221_EN_CH1 = 0x4000;
constexpr U16 INA3221_EN_CH2 = 0x2000;
constexpr U16 INA3221_EN_CH3 = 0x1000;
constexpr U16 INA3221_REG_CH1_I = 1;
constexpr U16 INA3221_REG_CH1_V = 2;
constexpr U16 INA3221_REG_CH2_I = 3;
constexpr U16 INA3221_REG_CH2_V = 4;
constexpr U16 INA3221_REG_CH3_I = 5;
constexpr U16 INA3221_REG_CH3_V = 6;
constexpr U16 INA3221_V_AVG_1024 = 0x0E00; //1024
constexpr U16 INA3221_V_AVG = 0x0600; //64
constexpr U16 INA3221_V_TIME_MASK = 0x01c0;
constexpr U16 INA3221_V_TIME = 0x0100;
constexpr U16 INA3221_MAN_ID = 0x5449;
constexpr U16 INA3221_DEV_ID = 0x3220;
constexpr U16 INA3221_MODE = 0x7;
constexpr U16 INA3221_CONFIG = INA3221_MODE | INA3221_EN_CH1 | INA3221_EN_CH3 | INA3221_V_AVG | INA3221_V_TIME;




double get_current(U16 reg,double shunt) {

    int intval=(int) static_cast<short>(reg);
    int shifted=intval>>3;
    double volts=shifted*0.00004f;
    double amps=volts/shunt;
    return amps;
}



U16 BattAdc::read_reg(U16 add) {
    U16 val = 0;
    if (!_i2c)
        return 0;
    int retry=2;
    //Sometimes reg reads zero so retry if that happens
    while (retry--) {
        _i2c->read_word(_slave_address,add,&val);

        if (val) {
            ZDBG("I2C %x=%04x\n",add,val);
            return val;

        }

    }

    return val;





}

z_status BattAdc::write_reg(U16 reg, U16 data) {
   return _i2c->write_word(_slave_address,reg,data);
}

z_status BattAdc::init() {

    return zs_not_found;

}

z_status BattAdc::dump() {
    return zs_ok;

}

double BattAdc3221::get_batt_current(double shunt) {
    U16 batt_current_reg = read_reg(INA3221_REG_CH3_I);
    return  get_current(batt_current_reg,shunt);

}

double BattAdc3221::get_batt_volt() {
    U16 batt_volt_reg = read_reg(INA3221_REG_CH3_V);
    return  (double) batt_volt_reg / 1000;
}
double BattAdc3221::get_input_volt() {
    U16 input_volt_reg = read_reg(INA3221_REG_CH1_V);
    return  (double) input_volt_reg / 1000;
}

double BattAdc3221::get_input_current(double shunt) {
    U16 input_current_reg = read_reg(INA3221_REG_CH1_I);
    return  get_current(input_current_reg,shunt);


}


z_status BattAdc3221::init() {

    if (_i2c)
        return zs_ok;
    _i2c=gI2C.find_device(_slave_address,INA3221_MAN_ID,INA3221_DEV_ID);
    if (!_i2c)
        return zs_not_found;

    int res=write_reg(  0, INA3221_RESET);
    if (res!=zs_ok) {
        return Z_ERROR_MSG(zs_io_error,"BattAdc3221 initialization failed\n");
    }
    res=write_reg(  0, INA3221_CONFIG);
    if (res!=zs_ok) {
        return Z_ERROR_MSG(zs_io_error,"BattAdc3221 initialization failed\n");
    }
    return zs_ok;
}

constexpr U16 INA226_RESET = 0x8000;
constexpr U16 INA226_REG_CFG = 0;
constexpr U16 INA226_REG_V_SHUNT = 1;
constexpr U16 INA226_REG_V_BUS = 2;
constexpr U16 INA226_REG_P = 3;
constexpr U16 INA226_REG_I = 4;
constexpr U16 INA226_REG_CAL = 5;
constexpr U16 INA226_REG_MASK = 6;
constexpr U16 INA226_REG_ALERT = 7;


constexpr U16 INA226_AVG_MODE_MASK = 0x0E00;


constexpr U16 INA226_V_AVG = 0x0600; //64
constexpr U16 INA226_V_TIME_MASK = 0x01c0;
constexpr U16 INA226_V_TIME = 0x0100;
constexpr U16 INA226_MAN_ID = 0x5449;
constexpr U16 INA226_DEV_ID = 0x2260;
constexpr U16 INA226_MODE = 0x7;
constexpr U16 INA226_CONFIG = 0x4bb7;//INA226_MODE | INA3221_EN_CH1 | INA3221_EN_CH3 | INA3221_V_AVG | INA3221_V_TIME;



z_status BattAdc226::init() {

    if (_i2c)
        return zs_ok;
    _i2c=gI2C.find_device(_slave_address,INA226_MAN_ID,INA226_DEV_ID);
    if (!_i2c)
        return zs_not_found;

    int res=write_reg(  0, INA226_RESET);
    if (res!=zs_ok) {
        return Z_ERROR_MSG(zs_io_error,"BattAdc3221 initialization failed\n");
    }
    res=write_reg(  0, INA226_CONFIG);
    if (res!=zs_ok) {
        return Z_ERROR_MSG(zs_io_error,"BattAdc3221 initialization failed\n");
    }
    ZDBG("226 Found and initialized\n");
    return zs_ok;
}

double BattAdc226::get_batt_current(double shunt) {
    U16 batt_current_reg = read_reg(INA226_REG_V_SHUNT);

    double intval=(int) static_cast<short>(batt_current_reg);
    ZDBG("intval=%d\n",intval);
    double volts=intval*2.5/1000000;;
    if (intval>0) {

    }
    else {

    }

    double amps=volts/shunt;
    return amps;

    return  get_current(batt_current_reg,shunt);

}

double BattAdc226::get_batt_volt() {
    U16 batt_volt_reg = read_reg(INA226_REG_V_BUS);
    return  (double) batt_volt_reg *1.25 /1000;
}