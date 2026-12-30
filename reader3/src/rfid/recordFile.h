//
// Created by ac on 2/2/26.
//

#ifndef ZIPOSOFT_RECORDFILE_H
#define ZIPOSOFT_RECORDFILE_H

#include "pch.h"
#include "rfid.h"

class RecordFile;
extern ctext record_file_done_dir;

enum FilteredReadState {
    fr_type_arrived,
    fr_type_signal_going_up,
    fr_type_peaked,
    fr_type_departed,

};

struct Visit {
    z_string _epc;
    U64 _ts_enter;
    U64 _ts_peak;
    U64 _ts_exit;
    U32 _count;
    U8 _ant_mask=0;
    U8 _ant_hi=0;
    U8 _rssi_hi=0;

};


typedef std::vector<Visit> Visits;
class VisitProcess;
class RfidTag
{
public:
    RfidTag(RfidRead* r,ctext epc_str,U32 index)
    {
        _index=index;
        _epc=epc_str;
    }
    z_time   _ts_first_time_seen ;
    z_time   _ts_last_time_seen ;
    z_time   _ts_rssi_high ;
    z_time   _ts_next_check_required;

    z_string _epc;
    bool _peaked=false;
    U8 _last_rssi=0;
    U8 _rssi_high=0;
    U8 _ant_mask=0;
    U8 _ant_hi=0;
    U32 _count_total = 0;
    //U32 _count_hi = 0;
    U32 _index=0;

    //int _index=0;
    void writeOut(z_stream& s,U64 writeTs);
    void writeJson(z_json_stream& s);
    FilteredReadState _state=fr_type_arrived;
    // return time to check next
    //

    /**
     *
     * @param read
     * @param s
     * @return timestamp of next check in
     */
    z_time processRead (RfidRead* read,VisitProcess& s);

    // return true if it can be removed
    bool processCheck (VisitProcess& s,const z_time& now);
    bool isDeparted() {
        return _state==fr_type_departed;
    }

    Visit get_visit();

};

class RecordFile {

    z_string _path;
    z_string _name;
    z_string _type;
    z_string _fullpath;
    z_time _time_opened;
    z_string _time_opened_str;
    z_file_out _file;

    z_stream_multi _stream;

public:
    RecordFile() {

    }
    virtual ~RecordFile() {
        close_copy();
    }
    bool is_open() {

        return _file.is_open();
    }
    void flush() {
        _file.flush();
        ZDBGS.flush();
    }
    ctext getLiveFileName() {
        return _name;
    }
    z_status writeRfidRead(RfidRead* read,ctext epc);
    z_status write(RfidRead* read,ctext type);
    z_status open_new(ctext path,ctext type,z_time ts);
    z_status close_copy();
    z_stream& get_stream() {
        return _stream;
    }

};


#endif //ZIPOSOFT_RECORDFILE_H