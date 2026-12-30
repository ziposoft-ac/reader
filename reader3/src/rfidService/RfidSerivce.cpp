//
// Created by ac on 7/17/26.
//
#include "RfidService.h"
#include "../api/IoApi.h"


struct Counter {
    U64 count;

};
void RfidService::callbackVisitNotify() {
    //ZDBG("callbackVisitNotify\n");
    if (_getGetVisitsCd)
        _getGetVisitsCd->complete_req_all();

}


z_status RfidService::initialize() {
    z_status status=Service::initialize();
    if (status)
        return status;


    init_logfile();
    if (_simulate) {
        ZDBG("Simulate is on\n");
        _reader= &simRace;
        //_reader= &simulator;

    }
    else
        _reader= &cfmu804;

    LedSet_t set={LedRed,true  };
    size_t s=sizeof(set);
    ctext buffer=(ctext)&set;


    // TODO this is horrible
    int retry=10;
    while (retry--) {
        status=ioLedSet({LedRed,true  });
        if (status==zs_ok)
            break;

        z_sleep_ms(100);


    }

    ioLedSet({LedGreen,false  });

    //command_handler_start();
    ws.start();
    //mq.run("/rfidservice");
    _reader->open();
    _visits.initialize();
    //ZDBGS.add_stdout();

    reg_func("config",&RfidService::post_config);
    reg_func("stopstart_raw",&RfidService::post_start_stop_raw);
    reg_func("stopstart_visits",&RfidService::post_start_stop_visits);
    reg_func("status",&RfidService::get_status);

    reg_func("program_bcd",&RfidService::post_program_bcd);
    reg_func("program_epc",&RfidService::post_program_epc);
    reg_func("read_one",&RfidService::get_read_one);


    _getRawReadsCd=reg_func("reads_raw",&RfidService::getRawReads);
    _getGetVisitsCd=reg_func("visits",&RfidService::getVisits);



    getRfidReader().register_cb_queue_empty(this,[this]() {
        //ZDBG("rfid queue empty\n");
        if (_getRawReadsCd)
            _getRawReadsCd->complete_req_all();
        return true;
    });


    ws.register_consumer(this);
    //mq.register_consumer(this);
    return zs_ok;
};

ZMETA(RfidService) {
    ZBASE(Service);
    ZOBJ_X(cfmu804,"rfid",ZFF_PROP_DEF,"cf-804 module");
    ZOBJ(ws);
    ZOBJ(simulator);
    ZOBJ(simRace);
    ZPROP(_simulate);
    ZOBJ(_visits);
    ZOBJ(apiTest);

    ZACT(simulate_on);
    ZACT(simulate_off);
    ZACT(simulate_file);
    ZACT(simulate_manual);


};
ROOT_SERVICE(RfidService);

RfidReader& getRfidReader() {
    return gRfidService.getRfidReader();
}

void gCallbackVisitNotify() {
    gRfidService.callbackVisitNotify();

}
