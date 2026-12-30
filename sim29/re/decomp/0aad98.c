// evap_timeshare_100ms @ 0aad98  (446 bytes)

/* 100 ms (task 0x32 0d2a3e): 6-state EVAP vs lambda-adaptation time-sharing arbiter (0xE0F0=0..5)
   alternating purge window (0xFD2A.15, 240 s/50 s) and lambda-adapt pause (0xFD2A.14, 50 s) using
   0xFD48.10/.12 */

void evap_timeshare_100ms(void)

{
  short sVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar2 = v_evap_ts_state;
  switch(uVar2) {
  case 0:
    uVar3 = v_fan_evap_flags_fd28;
    if ((uVar3 & 8) != 0) {
      v_evap_ts_state = 1;
      uVar3 = c_evap_ts_ph1_dur;
      if (c_evap_ts_ph1_dur < 2) {
        uVar3 = 1;
      }
      v_evap_ts_tmr_a = uVar3;
      DAT_00ca30 = uVar3;
      uVar3 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar3 & 0xbfff;
      return;
    }
    uVar3 = v_evap_flags_fd2a;
    if ((uVar3 & 0x1000) != 0) {
      uVar3 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar3 | 0x4000;
      return;
    }
    break;
  case 1:
  case 2:
    uVar3 = v_fan_evap_flags_fd28;
    if ((uVar3 & 8) == 0) {
      v_evap_ts_state = 4;
      return;
    }
    uVar3 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar3 | 0x8000;
    sVar1 = v_evap_ts_tmr_a;
    if (sVar1 == 0) {
      v_evap_ts_state = 5;
      uVar3 = c_evap_ts_pause_dur;
      if (c_evap_ts_pause_dur < 2) {
        uVar3 = 1;
      }
      v_evap_ts_pause_tmr = uVar3;
      DAT_00ca34 = 0;
      return;
    }
    sVar1 = v_evap_ts_tmr_a;
    v_evap_ts_tmr_a = sVar1 + -1;
    sVar1 = DAT_00ca30;
    DAT_00ca30 = sVar1 + -1;
    return;
  case 3:
    sVar1 = DAT_00ca34;
    if (sVar1 != 0) {
      DAT_00ca34 = sVar1 + -1;
    }
    sVar1 = v_evap_ts_pause_tmr;
    if (sVar1 != 0) {
      v_evap_ts_pause_tmr = sVar1 + -1;
    }
    sVar1 = DAT_00ca34;
    if ((sVar1 == 0) &&
       (((sVar1 = v_evap_ts_pause_tmr, sVar1 == 0 && (uVar3 = v_knk_flags_b, (uVar3 & 0x1000) == 0))
        || (uVar3 = v_knk_flags_b, (uVar3 & 0x400) != 0)))) {
      uVar3 = v_fan_evap_flags_fd28;
      if ((uVar3 & 8) != 0) {
        v_evap_ts_state = 2;
        uVar3 = c_evap_ts_ph2_dur;
        if (c_evap_ts_ph2_dur < 2) {
          uVar3 = 1;
        }
        v_evap_ts_tmr_a = uVar3;
        DAT_00ca30 = uVar3;
        uVar3 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar3 & 0xbfff;
        return;
      }
      v_evap_ts_state = 4;
      return;
    }
    uVar3 = v_evap_flags_fd2a;
    if ((uVar3 & 0x1000) != 0) {
      uVar3 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar3 | 0x4000;
      return;
    }
    break;
  case 4:
    uVar3 = v_fan_evap_flags_fd28;
    if ((uVar3 & 8) != 0) {
      v_evap_ts_state = 2;
      uVar3 = c_evap_ts_ph2_dur;
      if (c_evap_ts_ph2_dur < 2) {
        uVar3 = 1;
      }
      v_evap_ts_tmr_a = uVar3;
      DAT_00ca30 = uVar3;
      uVar3 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar3 & 0xbfff;
      return;
    }
    uVar3 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar3 & 0x7fff;
    uVar3 = v_evap_flags_fd2a;
    if ((uVar3 & 0x1000) != 0) {
      uVar3 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar3 | 0x4000;
      return;
    }
    break;
  case 5:
    uVar3 = v_fan_evap_flags_fd28;
    if ((uVar3 & 8) == 0) {
      v_evap_ts_state = 4;
      return;
    }
    sVar1 = v_evap_ts_pause_tmr;
    if (sVar1 != 0) {
      v_evap_ts_pause_tmr = sVar1 + -1;
    }
    sVar1 = DAT_00ca34;
    if (sVar1 != 0) {
      DAT_00ca34 = sVar1 + -1;
    }
    uVar3 = v_knk_flags_b;
    if ((uVar3 & 0x1000) == 0) {
      sVar1 = DAT_00ca34;
      if ((sVar1 == 0) && (sVar1 = v_evap_ts_pause_tmr, sVar1 == 0)) {
        v_evap_ts_state = 2;
        uVar3 = c_evap_ts_ph2_dur;
        if (c_evap_ts_ph2_dur < 2) {
          uVar3 = 1;
        }
        v_evap_ts_tmr_a = uVar3;
        DAT_00ca30 = uVar3;
        return;
      }
      sVar1 = DAT_00ca30;
      if (sVar1 == 0) {
        uVar3 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar3 & 0x7fff;
        return;
      }
      sVar1 = DAT_00ca30;
      DAT_00ca30 = sVar1 + -1;
      return;
    }
    v_evap_ts_state = 3;
    uVar3 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar3 & 0x7fff;
    return;
  default:
    v_evap_ts_state = 0;
    DAT_00ca34 = 0;
    v_evap_ts_pause_tmr = 0;
    DAT_00ca30 = 0;
    v_evap_ts_tmr_a = 0;
    uVar3 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar3 & 0xbfff;
    uVar3 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar3 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0aad98  movb RL4,0xe0f0
0aad9c  cmpb RL4,#0x5
0aad9e  default: jmpa cc_UGT,0x0aaf3c
0aada2  movbz r4,RL4
0aada4  shl r4,#0x1
0aada6  add r4,#0x5ece
0aadaa  mov r4,[r4]
0aadac  switchD: jmpi cc_UC,[r4]
0aadae  caseD_0: jnb 0xfd28.0x3,0x0aadd6
0aadb2  movb RL4,#0x1
0aadb4  movb 0xe0f0,RL4
0aadb8  mov r4,0x1de6
0aadbc  cmp r4,#0x1
0aadbe  jmpr cc_ULE,0x0aadc8
0aadc0  jmpr cc_UC,0x0aadc2
0aadc2  LAB_0aadc2: mov r4,0x1de6
0aadc6  jmpr cc_UC,0x0aadca
0aadc8  LAB_0aadc8: mov r4,#0x1
0aadca  LAB_0aadca: mov 0xca2e,r4
0aadce  mov 0xca30,r4
0aadd2  bclr 0xfd2a.0xe
0aadd4  rets
0aadd6  LAB_0aadd6: jb 0xfd2a.0xc,0x0aadde
0aadda  jmpa cc_UC,0x0aaf54
0aadde  LAB_0aadde: bset 0xfd2a.0xe
0aade0  rets
0aade2  caseD_1: jb 0xfd28.0x3,0x0aadee
0aade6  movb RL4,#0x4
0aade8  movb 0xe0f0,RL4
0aadec  rets
0aadee  LAB_0aadee: bset 0xfd2a.0xf
0aadf0  mov r4,0xca2e
0aadf4  cmp r4,#0x0
0aadf6  jmpr cc_NE,0x0aae1a
0aadf8  movb RL4,#0x5
0aadfa  movb 0xe0f0,RL4
0aadfe  mov r4,0x1ea0
0aae02  cmp r4,#0x1
0aae04  jmpr cc_ULE,0x0aae0e
0aae06  jmpr cc_UC,0x0aae08
0aae08  LAB_0aae08: mov r4,0x1ea0
0aae0c  jmpr cc_UC,0x0aae10
0aae0e  LAB_0aae0e: mov r4,#0x1
0aae10  LAB_0aae10: mov 0xca32,r4
0aae14  mov 0xca34,0xff1c
0aae18  rets
0aae1a  LAB_0aae1a: add 0xca2e,0xff1e
0aae1e  add 0xca30,0xff1e
0aae22  rets
0aae24  caseD_3: mov r4,0xca34
0aae28  cmp r4,#0x0
0aae2a  jmpr cc_EQ,0x0aae32
0aae2c  sub r4,#0x1
0aae2e  mov 0xca34,r4
0aae32  LAB_0aae32: mov r4,0xca32
0aae36  cmp r4,#0x0
0aae38  jmpr cc_EQ,0x0aae40
0aae3a  sub r4,#0x1
0aae3c  mov 0xca32,r4
0aae40  LAB_0aae40: mov r4,0xca34
0aae44  cmp r4,#0x0
0aae46  jmpr cc_NE,0x0aae88
0aae48  mov r5,0xca32
0aae4c  cmp r5,#0x0
0aae4e  jmpr cc_NE,0x0aae54
0aae50  jnb 0xfd48.0xc,0x0aae58
0aae54  LAB_0aae54: jnb 0xfd48.0xa,0x0aae88
0aae58  LAB_0aae58: jnb 0xfd28.0x3,0x0aae80
0aae5c  movb RL4,#0x2
0aae5e  movb 0xe0f0,RL4
0aae62  mov r4,0x1de8
0aae66  cmp r4,#0x1
0aae68  jmpr cc_ULE,0x0aae72
0aae6a  jmpr cc_UC,0x0aae6c
0aae6c  LAB_0aae6c: mov r4,0x1de8
0aae70  jmpr cc_UC,0x0aae74
0aae72  LAB_0aae72: mov r4,#0x1
0aae74  LAB_0aae74: mov 0xca2e,r4
0aae78  mov 0xca30,r4
0aae7c  bclr 0xfd2a.0xe
0aae7e  rets
0aae80  LAB_0aae80: movb RL4,#0x4
0aae82  movb 0xe0f0,RL4
0aae86  rets
0aae88  LAB_0aae88: jnb 0xfd2a.0xc,0x0aaf54
0aae8c  bset 0xfd2a.0xe
0aae8e  rets
0aae90  caseD_4: jnb 0xfd28.0x3,0x0aaeb8
0aae94  movb RL4,#0x2
0aae96  movb 0xe0f0,RL4
0aae9a  mov r4,0x1de8
0aae9e  cmp r4,#0x1
0aaea0  jmpr cc_ULE,0x0aaeaa
0aaea2  jmpr cc_UC,0x0aaea4
0aaea4  LAB_0aaea4: mov r4,0x1de8
0aaea8  jmpr cc_UC,0x0aaeac
0aaeaa  LAB_0aaeaa: mov r4,#0x1
0aaeac  LAB_0aaeac: mov 0xca2e,r4
0aaeb0  mov 0xca30,r4
0aaeb4  bclr 0xfd2a.0xe
0aaeb6  rets
0aaeb8  LAB_0aaeb8: bclr 0xfd2a.0xf
0aaeba  jnb 0xfd2a.0xc,0x0aaf54
0aaebe  bset 0xfd2a.0xe
0aaec0  rets
0aaec2  caseD_5: jnb 0xfd28.0x3,0x0aaf34
0aaec6  mov r4,0xca32
0aaeca  cmp r4,#0x0
0aaecc  jmpr cc_EQ,0x0aaed4
0aaece  sub r4,#0x1
0aaed0  mov 0xca32,r4
0aaed4  LAB_0aaed4: mov r4,0xca34
0aaed8  cmp r4,#0x0
0aaeda  jmpr cc_EQ,0x0aaee2
0aaedc  sub r4,#0x1
0aaede  mov 0xca34,r4
0aaee2  LAB_0aaee2: jnb 0xfd48.0xc,0x0aaef0
0aaee6  movb RL4,#0x3
0aaee8  movb 0xe0f0,RL4
0aaeec  bclr 0xfd2a.0xf
0aaeee  rets
0aaef0  LAB_0aaef0: mov r4,0xca34
0aaef4  cmp r4,#0x0
0aaef6  jmpr cc_NE,0x0aaf22
0aaef8  mov r5,0xca32
0aaefc  cmp r5,#0x0
0aaefe  jmpr cc_NE,0x0aaf22
0aaf00  movb RL4,#0x2
0aaf02  movb 0xe0f0,RL4
0aaf06  mov r4,0x1de8
0aaf0a  cmp r4,#0x1
0aaf0c  jmpr cc_ULE,0x0aaf16
0aaf0e  jmpr cc_UC,0x0aaf10
0aaf10  LAB_0aaf10: mov r4,0x1de8
0aaf14  jmpr cc_UC,0x0aaf18
0aaf16  LAB_0aaf16: mov r4,#0x1
0aaf18  LAB_0aaf18: mov 0xca2e,r4
0aaf1c  mov 0xca30,r4
0aaf20  rets
0aaf22  LAB_0aaf22: mov r4,0xca30
0aaf26  cmp r4,#0x0
0aaf28  jmpr cc_NE,0x0aaf2e
0aaf2a  bclr 0xfd2a.0xf
0aaf2c  rets
0aaf2e  LAB_0aaf2e: add 0xca30,0xff1e
0aaf32  rets
0aaf34  LAB_0aaf34: movb RL4,#0x4
0aaf36  movb 0xe0f0,RL4
0aaf3a  rets
0aaf3c  LAB_0aaf3c: movb 0xe0f0,0xff1c
0aaf40  mov 0xca34,0xff1c
0aaf44  mov 0xca32,0xff1c
0aaf48  mov 0xca30,0xff1c
0aaf4c  mov 0xca2e,0xff1c
0aaf50  bclr 0xfd2a.0xe
0aaf52  bclr 0xfd2a.0xf
0aaf54  LAB_0aaf54: rets
*/
