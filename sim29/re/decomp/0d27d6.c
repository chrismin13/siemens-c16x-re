// sys_task_0d_10ms_io_wdm @ 0d27d6  (36 bytes)

/* Task 0x0D (10 ms Q1 HW I/O & WDM): ECU mode 09a416, switch sample 0e68ea, alternates sys_wdm_task
   (0e6ffc) and io_odrv_cyclic (0e5f02) order by v_mon_wdm_flags.2 */

void sys_task_0d_10ms_io_wdm(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  sys_ecu_state_sm();
  io_dig_inputs_sample();
  uVar1 = DAT_00fd98;
  uVar3 = v_mon_wdm_flags;
  uVar2 = DAT_00fd98;
  DAT_00fd98 = uVar2 & 0xfffb | uVar3 & 4;
  uVar2 = v_mon_wdm_flags;
  if ((uVar2 & 4) == 0) {
    sys_wdm_task();
    io_odrv_cyclic();
    return;
  }
  io_odrv_cyclic();
  sys_wdm_task();
  return;
}


/* ---- disassembly ----
0d27d6  calls 0x09a416
0d27da  calls 0x0e68ea
0d27de  bmov 0xfd98.0x2,0xfd9a.0x2
0d27e2  jnb 0xfd9a.0x2,0x0d27f0
0d27e6  calls 0x0e5f02
0d27ea  calls 0x0e6ffc
0d27ee  rets
0d27f0  LAB_0d27f0: calls 0x0e6ffc
0d27f4  calls 0x0e5f02
0d27f8  rets
*/
