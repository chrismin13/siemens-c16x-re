// cam_ctrl_state @ 0bc236  (568 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* VVT release state machine 0xD3EA (0 off, 1 wait/park, 2 active, 3 fault, 4 re-adapt) & reason
   0xD3EC: gates on FD4E.6, rev countdown 0xC941, ubatt 70416..7040E, min oil 703CD (-40 C), max oil
   91B6C (780F4=160 C) with hysteresis 703C2 (3 C), faults FD50.1/.9 */

void cam_ctrl_state(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  if (v_cam_ctrl_state == 0) {
    if ((v_cam_flags & 2) != 0) {
      v_cam_ctrl_state = 3;
      _v_cam_ctrl_reason = 10;
      return;
    }
    if (((((v_idle_cl_flags & 0x40) != 0) && (DAT_00c941 == '\0')) &&
        (c_cam_state_oil_min <= v_oil_temp)) &&
       (((c_cam_state_ubatt_min <= v_ubatt && (v_ubatt <= c_cam_state_ubatt_max)) &&
        ((v_cam_flags & 0x200) == 0)))) {
      v_cam_ctrl_state = 1;
      _v_cam_ctrl_reason = 9;
      return;
    }
    if (DAT_00c941 != '\0') {
      DAT_00c941 = DAT_00c941 + -1;
      return;
    }
  }
  else if (v_cam_ctrl_state == 1) {
    if ((v_cam_flags & 2) != 0) {
      v_cam_ctrl_state = 3;
      _v_cam_ctrl_reason = 0xd;
      return;
    }
    bVar1 = lib_sub_sat_u8(c_cam_state_oil_min,c_cam_oil_temp_hys);
    if (((v_oil_temp < bVar1) || (v_ubatt < c_cam_state_ubatt_min)) ||
       ((c_cam_state_ubatt_max < v_ubatt || ((v_cam_flags & 0x200) != 0)))) {
      v_cam_ctrl_state = 0;
      _v_cam_ctrl_reason = 0xe;
      return;
    }
    if ((v_idle_cl_flags & 0x80) == 0) {
      v_cam_ctrl_state = 4;
      _v_cam_ctrl_reason = 0xc;
      return;
    }
    uVar2 = lib_map1d_u8_x8(0x9b6c,v_rpm32);
    bVar1 = lib_sub_sat_u8(uVar2,c_cam_oil_temp_hys);
    if (((v_oil_temp < bVar1) &&
        (((DAT_00d4e5 != '\0' && (DAT_00d4ca != '\0')) || (DAT_00d4e5 == '\0')))) &&
       (((DAT_00d619 != '\0' && (DAT_00d5fe != '\0')) || (DAT_00d619 == '\0')))) {
      v_cam_ctrl_state = 2;
      _v_cam_ctrl_reason = 0xb;
      return;
    }
  }
  else if (v_cam_ctrl_state == 4) {
    if ((v_cam_flags & 2) != 0) {
      v_cam_ctrl_state = 3;
      _v_cam_ctrl_reason = 4;
      return;
    }
    bVar1 = lib_sub_sat_u8(c_cam_state_oil_min,c_cam_oil_temp_hys);
    if (((v_oil_temp < bVar1) || (v_ubatt < c_cam_state_ubatt_min)) ||
       ((c_cam_state_ubatt_max < v_ubatt || ((v_cam_flags & 0x200) != 0)))) {
      v_cam_ctrl_state = 0;
      _v_cam_ctrl_reason = 1;
      return;
    }
    if (((v_idle_cl_flags & 0x80) != 0) && (_v_cam_ctrl_reason == 0xc)) {
      v_cam_ctrl_state = 1;
      _v_cam_ctrl_reason = 2;
      return;
    }
    if ((_v_cam_ctrl_reason == 5) &&
       (((v_idle_cl_flags & 0x200) != 0 || ((v_idle_cl_flags & 0x100) == 0)))) {
      v_cam_ctrl_state = 2;
      _v_cam_ctrl_reason = 3;
      return;
    }
  }
  else if (v_cam_ctrl_state == 2) {
    if ((v_cam_flags & 2) != 0) {
      v_cam_ctrl_state = 3;
      _v_cam_ctrl_reason = 6;
      return;
    }
    bVar1 = lib_sub_sat_u8(c_cam_state_oil_min,c_cam_oil_temp_hys);
    if ((((v_oil_temp < bVar1) || (c_cam_state_ubatt_max < v_ubatt)) ||
        (v_ubatt < c_cam_state_ubatt_min)) || ((v_cam_flags & 0x200) != 0)) {
      v_cam_ctrl_state = 0;
      _v_cam_ctrl_reason = 7;
      return;
    }
    bVar1 = lib_map1d_u8_x8(0x9b6c,v_rpm32);
    if (((bVar1 < v_oil_temp) || (DAT_00d4e5 != '\0')) || (DAT_00d619 != '\0')) {
      v_cam_ctrl_state = 1;
      _v_cam_ctrl_reason = 8;
      return;
    }
    if ((v_idle_cl_flags & 0x100) != 0) {
      v_cam_ctrl_state = 4;
      _v_cam_ctrl_reason = 5;
      return;
    }
  }
  else {
    v_cam_ctrl_state = 3;
  }
  return;
}


/* ---- disassembly ----
0bc236  mov r12,0xd3ea
0bc23a  jmpr cc_EQ,0x0bc252
0bc23c  cmp r12,#0x1
0bc23e  jmpa cc_EQ,0x0bc2ae
0bc242  cmp r12,#0x4
0bc244  jmpa cc_EQ,0x0bc35c
0bc248  cmp r12,#0x2
0bc24a  jmpa cc_EQ,0x0bc3e0
0bc24e  jmpa cc_UC,0x0bc466
0bc252  LAB_0bc252: jnb 0xfd50.0x1,0x0bc264
0bc256  mov r12,#0x3
0bc258  mov 0xd3ea,r12
0bc25c  mov r13,#0xa
0bc25e  mov 0xd3ec,r13
0bc262  rets
0bc264  LAB_0bc264: jnb 0xfd4e.0x6,0x0bc29e
0bc268  movb RL1,0xc941
0bc26c  jmpr cc_NE,0x0bc29e
0bc26e  movb RL2,0xcb19
0bc272  cmpb RL2,0x3cd
0bc276  jmpr cc_C,0x0bc29e
0bc278  movb RL3,0xcd3a
0bc27c  cmpb RL3,0x416
0bc280  jmpr cc_C,0x0bc29e
0bc282  movb RL3,0xcd3a
0bc286  cmpb RL3,0x40e
0bc28a  jmpr cc_UGT,0x0bc29e
0bc28c  jb 0xfd50.0x9,0x0bc29e
0bc290  mov r12,#0x1
0bc292  mov 0xd3ea,r12
0bc296  mov r13,#0x9
0bc298  mov 0xd3ec,r13
0bc29c  rets
0bc29e  LAB_0bc29e: movb RL1,0xc941
0bc2a2  cmpb RL1,#0x0
0bc2a4  jmpa cc_ULE,0x0bc46c
0bc2a8  addb 0xc941,0xff1e
0bc2ac  rets
0bc2ae  LAB_0bc2ae: jnb 0xfd50.0x1,0x0bc2c0
0bc2b2  mov r12,#0x3
0bc2b4  mov 0xd3ea,r12
0bc2b8  mov r13,#0xd
0bc2ba  mov 0xd3ec,r13
0bc2be  rets
0bc2c0  LAB_0bc2c0: movbz r12,0x3cd
0bc2c4  movbz r13,0x3c2
0bc2c8  calls 0x0a4e94
0bc2cc  cmpb RL4,0xcb19
0bc2d0  jmpr cc_UGT,0x0bc2ea
0bc2d2  movb RL1,0xcd3a
0bc2d6  cmpb RL1,0x416
0bc2da  jmpr cc_C,0x0bc2ea
0bc2dc  movb RL1,0xcd3a
0bc2e0  cmpb RL1,0x40e
0bc2e4  jmpr cc_UGT,0x0bc2ea
0bc2e6  jnb 0xfd50.0x9,0x0bc2f6
0bc2ea  LAB_0bc2ea: mov 0xd3ea,0xff1c
0bc2ee  mov r12,#0xe
0bc2f0  mov 0xd3ec,r12
0bc2f4  rets
0bc2f6  LAB_0bc2f6: jb 0xfd4e.0x7,0x0bc308
0bc2fa  mov r12,#0x4
0bc2fc  mov 0xd3ea,r12
0bc300  mov r13,#0xc
0bc302  mov 0xd3ec,r13
0bc306  rets
0bc308  LAB_0bc308: mov r12,#0x9b6c
0bc30c  movbz r13,0xcada
0bc310  calls 0x0a349a
0bc314  movbz r12,RL4
0bc316  movbz r13,0x3c2
0bc31a  calls 0x0a4e94
0bc31e  cmpb RL4,0xcb19
0bc322  jmpa cc_ULE,0x0bc46c
0bc326  movb RL1,0xd4e5
0bc32a  jmpr cc_EQ,0x0bc332
0bc32c  movb RL2,0xd4ca
0bc330  jmpr cc_NE,0x0bc33a
0bc332  LAB_0bc332: movb RL1,0xd4e5
0bc336  jmpa cc_NE,0x0bc46c
0bc33a  LAB_0bc33a: movb RL1,0xd619
0bc33e  jmpr cc_EQ,0x0bc346
0bc340  movb RL2,0xd5fe
0bc344  jmpr cc_NE,0x0bc34e
0bc346  LAB_0bc346: movb RL1,0xd619
0bc34a  jmpa cc_NE,0x0bc46c
0bc34e  LAB_0bc34e: mov r12,#0x2
0bc350  mov 0xd3ea,r12
0bc354  mov r13,#0xb
0bc356  mov 0xd3ec,r13
0bc35a  rets
0bc35c  LAB_0bc35c: jnb 0xfd50.0x1,0x0bc36e
0bc360  mov r12,#0x3
0bc362  mov 0xd3ea,r12
0bc366  mov r13,#0x4
0bc368  mov 0xd3ec,r13
0bc36c  rets
0bc36e  LAB_0bc36e: movbz r12,0x3cd
0bc372  movbz r13,0x3c2
0bc376  calls 0x0a4e94
0bc37a  cmpb RL4,0xcb19
0bc37e  jmpr cc_UGT,0x0bc398
0bc380  movb RL1,0xcd3a
0bc384  cmpb RL1,0x416
0bc388  jmpr cc_C,0x0bc398
0bc38a  movb RL1,0xcd3a
0bc38e  cmpb RL1,0x40e
0bc392  jmpr cc_UGT,0x0bc398
0bc394  jnb 0xfd50.0x9,0x0bc3a4
0bc398  LAB_0bc398: mov 0xd3ea,0xff1c
0bc39c  mov r12,#0x1
0bc39e  mov 0xd3ec,r12
0bc3a2  rets
0bc3a4  LAB_0bc3a4: jnb 0xfd4e.0x7,0x0bc3c0
0bc3a8  mov r12,0xd3ec
0bc3ac  cmp r12,#0xc
0bc3b0  jmpr cc_NE,0x0bc3c0
0bc3b2  mov r13,#0x1
0bc3b4  mov 0xd3ea,r13
0bc3b8  mov r14,#0x2
0bc3ba  mov 0xd3ec,r14
0bc3be  rets
0bc3c0  LAB_0bc3c0: mov r12,0xd3ec
0bc3c4  cmp r12,#0x5
0bc3c6  jmpa cc_NE,0x0bc46c
0bc3ca  jb 0xfd4e.0x9,0x0bc3d2
0bc3ce  jb 0xfd4e.0x8,0x0bc46c
0bc3d2  LAB_0bc3d2: mov r12,#0x2
0bc3d4  mov 0xd3ea,r12
0bc3d8  mov r13,#0x3
0bc3da  mov 0xd3ec,r13
0bc3de  rets
0bc3e0  LAB_0bc3e0: jnb 0xfd50.0x1,0x0bc3f2
0bc3e4  mov r12,#0x3
0bc3e6  mov 0xd3ea,r12
0bc3ea  mov r13,#0x6
0bc3ec  mov 0xd3ec,r13
0bc3f0  rets
0bc3f2  LAB_0bc3f2: movbz r12,0x3cd
0bc3f6  movbz r13,0x3c2
0bc3fa  calls 0x0a4e94
0bc3fe  cmpb RL4,0xcb19
0bc402  jmpr cc_UGT,0x0bc41c
0bc404  movb RL1,0xcd3a
0bc408  cmpb RL1,0x40e
0bc40c  jmpr cc_UGT,0x0bc41c
0bc40e  movb RL1,0xcd3a
0bc412  cmpb RL1,0x416
0bc416  jmpr cc_C,0x0bc41c
0bc418  jnb 0xfd50.0x9,0x0bc428
0bc41c  LAB_0bc41c: mov 0xd3ea,0xff1c
0bc420  mov r12,#0x7
0bc422  mov 0xd3ec,r12
0bc426  rets
0bc428  LAB_0bc428: mov r12,#0x9b6c
0bc42c  movbz r13,0xcada
0bc430  calls 0x0a349a
0bc434  cmpb RL4,0xcb19
0bc438  jmpr cc_C,0x0bc446
0bc43a  movb RL1,0xd4e5
0bc43e  jmpr cc_NE,0x0bc446
0bc440  movb RL2,0xd619
0bc444  jmpr cc_EQ,0x0bc454
0bc446  LAB_0bc446: mov r12,#0x1
0bc448  mov 0xd3ea,r12
0bc44c  mov r13,#0x8
0bc44e  mov 0xd3ec,r13
0bc452  rets
0bc454  LAB_0bc454: jnb 0xfd4e.0x8,0x0bc46c
0bc458  mov r12,#0x4
0bc45a  mov 0xd3ea,r12
0bc45e  mov r13,#0x5
0bc460  mov 0xd3ec,r13
0bc464  rets
0bc466  LAB_0bc466: mov r12,#0x3
0bc468  mov 0xd3ea,r12
0bc46c  LAB_0bc46c: rets
*/
