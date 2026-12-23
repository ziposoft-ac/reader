//
// Created by ac on 7/15/26.
//

#include "Battery.h"
#include "io/i2c.h"
#include "io/gpio.h"
#include "io/BeepPwm.h"



ZMETA(Battery) {
    ZACT(init);
    ZACT(dump);
    ZACT(start);
    ZACT(stop);
    ZACT(shutdown);
    ZPROP(_poll_interval);
    ZPROP(_debug);
    ZPROP(_adc);
    ZPROP(_shunt_battery);
    ZPROP(_shunt_input);
    ZPROP(_invert_charge_current);

};





int Battery::timer_callback(void *) {
    if (read())
        return 0; // quit if error
    BatteryChargeStatus new_status = batt_charge_status_invalid;

    if (_batt_current > 0.05) {
        new_status = batt_charge_status_charging;
    } else {
        if (_batt_current < 0.05) {
            new_status = batt_charge_status_discharging;
        } else {
            new_status = batt_charge_status_charged;
        }
    }
    int flash_count=1;
    if (_batt_volt>12) {
        flash_count=(_batt_volt-12)*10 +1;
    }

    ZDBG("batt %d flash count=%d , current=%lf volt=%lf\n",new_status,flash_count,_batt_current,_batt_volt);
    if (new_status==batt_charge_status_charging) {
     //   gGpio.ledGreen.flash(flash_count);
    }
    if (new_status==batt_charge_status_discharging) {
      //  gGpio.ledRed.flash(flash_count);
    }

    if (new_status != _status) {
        _status = new_status;

        switch (_status) {
            case batt_charge_status_charged: {
                ZDBG("batt_charge_status_charged\n");

                //gGpio.ledRed.on();
            }
            break;

            case batt_charge_status_discharging: {
                ZDBG("batt_charge_status_discharging\n");
               // gGpio.ledGreen.on();
                //gGpio.ledRed.off();
                gBeepPwm.pushTones({{1500, 50}, {1000, 50}, {500, 50}});
            }
            break;
            case batt_charge_status_charging: {
                ZDBG("batt_charge_status_charging\n");

               // root.beeper.pushBeeps({{500, 50}, {1000, 50}, {1500, 50}});

               // gGpio.ledGreen.off();
               // gGpio.ledRed.on();
            }
            break;
            default:
                break;
        }
    }
    return _poll_interval;
}

z_status Battery::start() {
    if (init()) return zs_io_error;

    _timer->start_ms_reset(100);
    return zs_ok;
}

z_status Battery::stop() {
    if (init()) return zs_io_error;
    _timer->stop();

    return zs_ok;
}



z_status Battery::read() {


    if (!_adc)
        return zs_not_open;


    _batt_volt = _adc->get_batt_volt();
    _batt_current = _adc->get_batt_current(_shunt_battery);
    if (_invert_charge_current)
        _batt_current-=_batt_current;
    _input_volt = _adc->get_input_volt();
    _input_current = _adc->get_input_current(_shunt_input);


    return zs_ok;
}

z_status Battery::dump() {
    if (read()) return zs_io_error;
    printf("batt voltage=%0.3lf\n", _batt_volt);
    printf("input voltage=%0.2lf\n", _input_volt);
    printf("batt current=%0.2lf\n", _batt_current);
    printf("input current=%0.2lf\n", _input_current);

    return zs_ok;
}

z_status Battery::json_get(z_json_stream &js) {
    js.set_pretty_print(true);
    js.obj_val_start("battery");

    js.keyval_float("batt_v", _batt_volt);
    js.keyval_float("input_v", _input_volt);
    js.keyval_float("batt_current", _batt_current);
    js.keyval_float("input_current", _input_current);
    js.keyval_int("ts", z_time_get_ticks_ms());
    js.obj_end();

    return zs_ok;
}

z_status Battery::init() {

    if (_init)
        return zs_ok;
    ZTF;
    BattAdc* adc=0;

    // absolutely horrendous
    do {
        adc=new BattAdc226();
        if (adc->init()==zs_ok)
            break;
        delete adc;
        adc=new BattAdc3221();

        if (adc->init()==zs_ok)
            break;
        delete adc;
        adc=new BattAdcDummy();
        adc->init();
    }while (0);
    _adc=adc;





    if (!_timer)
        _timer = CREATE_TIMER(Battery::timer_callback);

    _init=true;
    return zs_ok;
}

z_status Battery::shutdown() {
    if (_adc)
        delete _adc;
    _adc=0;
    _init=false;;

    return zs_ok;
}
