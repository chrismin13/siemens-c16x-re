// diag_devctl_inj_test @ 0db4aa  (156 bytes)

/* The injector click test of $AE A0: every 100 ms opens each chosen injector (CC10) for 20 ms
   (0xEA6). Engine at rest only (F3BE = 5, mask 0x91999), otherwise E3 and all tests end; FD80.12 is
   on meanwhile. Sprays petrol if there is fuel pressure. Stores nothing */

void diag_devctl_inj_test(void)

{
  v_eng_fc_flags = v_eng_fc_flags & 0xefff;
  if ((bRam091999 & v_eng_flags) == 0) {
    DAT_00d0cd = 3;
    DAT_00d0ce = 0;
    diag_devctl_abort_e3();
  }
  else {
    if (DAT_00c737 == -0x60) {
      v_inj_test_mask = DAT_00c738;
    }
    if (v_inj_test_mask == 0) {
      diag_devctl_inj_stop(bRam091999 & v_eng_flags);
      return;
    }
    DAT_00f662 = 2;
    v_eng_fc_flags = v_eng_fc_flags | 0x1000;
    if (v_crk_sync_state != '\x05') {
      v_sys_mode = v_sys_mode | 0x40;
      return;
    }
    if ((v_inj_test_mask & 1) != 0) {
      inj_test_pulse(0,0xea6);
    }
    if ((v_inj_test_mask & 2) != 0) {
      inj_test_pulse(1,0xea6);
    }
    if ((v_inj_test_mask & 4) != 0) {
      inj_test_pulse(2,0xea6);
    }
    if ((v_inj_test_mask & 8) != 0) {
      inj_test_pulse(3,0xea6);
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0db4aa  bclr 0xfd80.0xc
0db4ac  movbz r12,0x9999
0db4b0  and r12,0xfdbe
0db4b4  jmpa cc_EQ,0x0db536
0db4b8  movb RL1,0xc737
0db4bc  cmpb RL1,#0xa0
0db4c0  jmpr cc_NE,0x0db4ca
0db4c2  movb RL2,0xc738
0db4c6  movb 0xcc10,RL2
0db4ca  LAB_0db4ca: movb RL1,0xcc10
0db4ce  jmpr cc_EQ,0x0db530
0db4d0  mov r12,#0x2
0db4d2  mov 0xf662,r12
0db4d6  bset 0xfd80.0xc
0db4d8  movb RL2,0xf3be
0db4dc  cmpb RL2,#0x5
0db4de  jmpr cc_NE,0x0db526
0db4e0  jnb r1.0x0,0x0db4ee
0db4e4  mov r12,#0x0
0db4e6  mov r13,#0xea6
0db4ea  calls 0x09603e
0db4ee  LAB_0db4ee: movb RL1,0xcc10
0db4f2  jnb r1.0x1,0x0db500
0db4f6  mov r12,#0x1
0db4f8  mov r13,#0xea6
0db4fc  calls 0x09603e
0db500  LAB_0db500: movb RL1,0xcc10
0db504  jnb r1.0x2,0x0db512
0db508  mov r12,#0x2
0db50a  mov r13,#0xea6
0db50e  calls 0x09603e
0db512  LAB_0db512: movb RL1,0xcc10
0db516  jnb r1.0x3,0x0db544
0db51a  mov r12,#0x3
0db51c  mov r13,#0xea6
0db520  calls 0x09603e
0db524  rets
0db526  LAB_0db526: movb RL1,#0x40
0db52a  orb 0xce0c,RL1
0db52e  rets
0db530  LAB_0db530: calls 0x0db546
0db534  rets
0db536  LAB_0db536: movb RL1,#0x3
0db538  movb 0xd0cd,RL1
0db53c  movb 0xd0ce,0xff1c
0db540  calls 0x0ae094
0db544  LAB_0db544: rets
*/
