#!/usr/bin/env python3
"""Read passive DMM flight recorder; operate meter manually with no external voltage."""
import argparse
import datetime
import time
import serial
p=argparse.ArgumentParser()
p.add_argument("--port",default="/dev/ttyACM0")
a=p.parse_args()
names={1:"RX",2:"TX_QUEUED",3:"UART_START",4:"UART_STOP",5:"TX_TIMEOUT",6:"WATCHDOG",7:"POWER",8:"RX_ERRORS",9:"REJECTED",10:"TX_COMPLETE",11:"RAW_RX",12:"ERROR_FLAGS"}
filename="dmm_raw_a2_"+datetime.datetime.now().strftime("%Y%m%d_%H%M%S")+".txt"
with serial.Serial(a.port,115200,timeout=1) as s, open(filename,"w",buffering=1) as f:
    def query(c):
        s.write((c+"\n").encode())
        return s.readline().decode(errors="replace").strip()
    def log(line):
        print(line,flush=True)
        f.write(line+"\n")
    log(query("*IDN?"))
    cursor=None
    try:
        while True:
            info=query("SYST:DMM:TRACE:INFO?").split(",")
            if len(info)!=3 or info[0]!="2":
                raise RuntimeError("Trace firmware unavailable: "+str(info))
            oldest,end=map(int,info[1:])
            if cursor is None: cursor=oldest
            if cursor<oldest or cursor>end:
                log("GAP cursor=%d oldest=%d next=%d"%(cursor,oldest,end))
                cursor=oldest
            while cursor<end:
                row=query("SYST:DMM:TRACE:READ? "+str(cursor))
                if row=="MISS": break
                fields=row.split(",")
                if len(fields)!=6 or int(fields[0])!=cursor:
                    raise RuntimeError("Invalid trace response: "+row)
                event=int(fields[2])
                label=names.get(event,"UNKNOWN")
                if event==9:
                    label="FRAMER rejected="+fields[3]+" valid="+fields[4]
                if event==12:
                    flags=int(fields[3])
                    label+=" "+"|".join(name for bit,name in [(1,"ORE"),(2,"FE"),(4,"NE"),(256,"DMA_FIFO"),(512,"DMA_DIRECT"),(1024,"DMA_TRANSFER")] if flags&bit)
                log(row+" "+label)
                cursor+=1
            time.sleep(.03)
    except KeyboardInterrupt:
        pass
    finally:
        print("Saved:",filename)
