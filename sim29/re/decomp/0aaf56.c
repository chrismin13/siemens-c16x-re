// evap_timeshare_dur_calc @ 0aaf56  (120 bytes)

/* Computes EVAP purge phase duration 0xCA2E/0xCA30 from vapor concentration 0xC9F0 via map 0x91EC6
   (0xFD484) and thresholds 0xF189C/0xF189E (halved in Caterham 7U1LBA) */

void evap_timeshare_dur_calc(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = v_evap_vapor_conc;
  if (uVar1 < c_evap_ts_vap_hi) {
    uVar1 = v_evap_vapor_conc;
    if (c_evap_ts_vap_lo < uVar1) {
      uVar4 = lib_map1d_u16_x16(0x5ec6,uVar1);
      uVar1 = DAT_00d00a;
      uVar2 = DAT_00d00a;
      if (uVar4 == uVar2 || uVar4 < uVar1) {
        DAT_00ca30 = uVar4;
        v_evap_ts_tmr_a = uVar4;
      }
      else {
        uVar3 = DAT_00d00a;
        v_evap_ts_tmr_a = uVar3;
        DAT_00ca30 = uVar4;
      }
    }
    else {
      v_evap_ts_state = 5;
      DAT_00ca34 = DAT_0f1e1c;
      v_evap_ts_pause_tmr = c_evap_ts_pause_dur;
      DAT_00ca30 = 0;
      v_evap_ts_tmr_a = 0;
    }
  }
  else {
    uVar3 = lib_map1d_u16_x16(0x5ec6,uVar1);
    v_evap_ts_tmr_a = uVar3;
    DAT_00ca30 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0aaf56  mov [-r0],r9
0aaf58  mov r4,0xc9f0
0aaf5c  cmp r4,0x189e
0aaf60  jmpr cc_C,0x0aaf76
0aaf62  mov r12,#0x5ec6
0aaf66  mov r13,r4
0aaf68  calls 0x097dbc
0aaf6c  mov 0xca2e,r4
0aaf70  mov 0xca30,r4
0aaf74  jmpr cc_UC,0x0aafca
0aaf76  LAB_0aaf76: mov r4,0xc9f0
0aaf7a  cmp r4,0x189c
0aaf7e  jmpr cc_ULE,0x0aafac
0aaf80  mov r12,#0x5ec6
0aaf84  mov r13,r4
0aaf86  calls 0x097dbc
0aaf8a  mov r9,r4
0aaf8c  cmp r9,0xd00a
0aaf90  jmpr cc_ULE,0x0aafa0
0aaf92  mov r4,0xd00a
0aaf96  mov 0xca2e,r4
0aaf9a  mov 0xca30,r9
0aaf9e  jmpr cc_UC,0x0aafca
0aafa0  LAB_0aafa0: mov 0xca30,r9
0aafa4  mov r4,r9
0aafa6  mov 0xca2e,r4
0aafaa  jmpr cc_UC,0x0aafca
0aafac  LAB_0aafac: movb RL4,#0x5
0aafae  movb 0xe0f0,RL4
0aafb2  mov r4,0x1e1c
0aafb6  mov 0xca34,r4
0aafba  mov r5,0x1ea0
0aafbe  mov 0xca32,r5
0aafc2  mov 0xca30,0xff1c
0aafc6  mov 0xca2e,0xff1c
0aafca  LAB_0aafca: mov r9,[r0+]
0aafcc  rets
*/
