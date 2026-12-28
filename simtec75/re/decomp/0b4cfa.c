// obd_o2_release_task @ 0b4cfa  (10 bytes)

/* Every 100 ms (task 0x19): decides whether the fuel-cut checks of the two oxygen sensors may run,
   by the air that passed with and without fuel (FD40.0 front via 0b4d16, FD40.3 rear via 0b4d50;
   limits 7061e to 70624) */

void obd_o2_release_task(void)

{
  obd_o2_release_front();
  obd_o2_release_rear();
  return;
}


/* ---- disassembly ----
0b4cfa  calls 0x0b4d16
0b4cfe  calls 0x0b4d50
0b4d02  rets
*/
