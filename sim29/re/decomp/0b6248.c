// imm_task_100ms_timeout @ 0b6248  (596 bytes)

/* WARNING: Removing unreachable block (ram,0x0b63e2) */
/* 100 ms Q2 task 0x27 (0d29d4): PATS auth timeout 0xD7EF, retry/fail transitions, and speed-abort
   check 0b55b4 */

void imm_task_100ms_timeout(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  
  bVar3 = DAT_00d7f6;
  if ((bVar3 & 4) == 4) {
    cVar2 = DAT_00d7ef;
    DAT_00d7ef = cVar2 + -1;
    cVar2 = DAT_00d7ef;
    if (cVar2 == '\0') {
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xfb;
      uVar1 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar1 & 0xfbff;
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xfe;
      uVar1 = v_imm_sec_flags;
      if ((uVar1 & 0x20) == 0) {
        cVar2 = v_imm_paired_nvm;
        if (cVar2 == '\x01') {
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 | 0x20;
          uVar1 = v_imm_fault_mask;
          v_imm_fault_mask = uVar1 | 1;
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 | 0x800;
          uVar1 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar1 | 0x1000;
          v_imm_status_code = 0x80;
          imm_state_fail_enter();
        }
        else {
          v_imm_state = 5;
        }
      }
      else {
        uVar1 = v_imm_fault_mask;
        v_imm_fault_mask = uVar1 | 1;
        uVar1 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar1 | 0x20;
        uVar1 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar1 | 0x1000;
        imm_auth_pass_unlock();
        imm_state_pass_enter();
      }
    }
  }
  bVar3 = DAT_00d7f6;
  if ((bVar3 & 8) == 8) {
    cVar2 = DAT_00d7f0;
    DAT_00d7f0 = cVar2 + -1;
    cVar2 = DAT_00d7f0;
    if (cVar2 == '\0') {
      uVar1 = v_imm_fault_mask;
      v_imm_fault_mask = uVar1 | 4;
      uVar1 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar1 | 0x40;
      uVar1 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar1 | 0x800;
      uVar1 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar1 | 0x1000;
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xf7;
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xfe;
      sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,0);
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xfd;
      v_imm_status_code = 0x80;
      imm_state_fail_enter();
    }
  }
  bVar3 = DAT_00d7f6;
  if ((bVar3 & 0x10) == 0x10) {
    cVar2 = DAT_00d7f1;
    DAT_00d7f1 = cVar2 + -1;
    cVar2 = DAT_00d7f1;
    if (cVar2 == '\0') {
      uVar1 = v_imm_sec_flags;
      if ((uVar1 & 0x40) == 0) {
        sys_kl15_off_run_flags();
        uVar1 = v_imm_sec_flags;
        v_imm_sec_flags = uVar1 | 0x10;
        DAT_00e7ae = 2;
        DAT_00e7af = 3;
        uVar1 = v_imm_sec_flags;
        v_imm_sec_flags = uVar1 & 0xfff7;
        DAT_00e7ac = 1;
        DAT_00e7ad = 2;
      }
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xef;
    }
  }
  bVar3 = DAT_00d7f6;
  if ((bVar3 & 0x20) == 0x20) {
    cVar2 = DAT_00d7f2;
    DAT_00d7f2 = cVar2 + -1;
    cVar2 = DAT_00d7f2;
    if (cVar2 == '\0') {
      uVar1 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar1 | 0x100;
      uVar1 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar1 & 0xfbff;
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xfe;
      uVar1 = v_imm_fault_mask;
      v_imm_fault_mask = uVar1 | 2;
      uVar1 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar1 | 0x800;
      uVar1 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar1 | 0x1000;
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xfb;
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xdf;
      v_imm_status_code = 0x80;
      imm_state_fail_enter();
    }
  }
  bVar3 = DAT_00d7f6;
  if ((bVar3 & 0x40) == 0x40) {
    cVar2 = DAT_00d7f3;
    DAT_00d7f3 = cVar2 + -1;
    cVar2 = DAT_00d7f3;
    if (cVar2 == '\0') {
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xbf;
    }
  }
  bVar3 = DAT_00d7f6;
  if ((bVar3 & 1) == 1) {
    cVar2 = v_imm_state;
    if (cVar2 == '\x03') {
      cVar2 = v_rpm_u8;
      if (cVar2 == '\0') {
        imm_reverify_timer_arm();
      }
      else {
        bVar3 = DAT_00d7f7;
        DAT_00d7f7 = bVar3 & 0xfe;
        bVar3 = DAT_00d7f8;
        DAT_00d7f8 = bVar3 & 0xfb;
      }
    }
    else if (((cVar2 == '\x02') && (bVar3 = v_rpm_u8, DAT_0f1c7a < bVar3)) &&
            (cVar2 = DAT_00d7f1, cVar2 != '\0')) {
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 | 0x10;
    }
  }
  bVar3 = DAT_00d7f6;
  if (((bVar3 & 2) == 2) && (cVar2 = v_imm_state, cVar2 == '\x02')) {
    bVar3 = v_ubatt;
    if (bVar3 < 0x62) {
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0xf7;
    }
    else {
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 | 8;
    }
  }
  bVar3 = DAT_00d7f6;
  if ((bVar3 & 0x80) == 0x80) {
    cVar2 = DAT_00d7fe;
    DAT_00d7fe = cVar2 + -1;
    cVar2 = DAT_00d7fe;
    if (cVar2 == '\0') {
      bVar3 = DAT_00d7f6;
      DAT_00d7f6 = bVar3 & 0x7f;
      uVar1 = v_imm_sec_flags;
      if ((uVar1 & 0x20) != 0) {
        uVar1 = v_imm_sec_flags;
        v_imm_sec_flags = uVar1 & 0xffdf;
        DAT_00e7b0 = 1;
        DAT_00e7b1 = 2;
        nvm_lock_dispatch(1);
      }
    }
  }
  bVar3 = DAT_00d7f7;
  if ((bVar3 & 1) == 1) {
    imm_reverify_timeout();
  }
  bVar3 = DAT_00d7f7;
  if ((bVar3 & 2) == 2) {
    imm_vss_lockout_abort();
  }
  return;
}


/* ---- disassembly ----
0b6248  movbz r4,0xd7f6
0b624c  and r4,#0x4
0b624e  cmp r4,#0x4
0b6250  jmpr cc_NE,0x0b62b0
0b6252  addb 0xd7ef,0xff1e
0b6256  movb RL4,0xd7ef
0b625a  cmpb RL4,#0x0
0b625c  jmpr cc_UGT,0x0b62b0
0b625e  movb RL5,#0xfb
0b6262  andb 0xd7f6,RL5
0b6266  bclr 0xfdec.0xa
0b6268  movb RL3,#0xfe
0b626c  andb 0xd7f6,RL3
0b6270  jb 0xfdfe.0x5,0x0b6284
0b6274  movb RL2,0xd7d0
0b6278  cmpb RL2,#0x1
0b627a  jmpr cc_EQ,0x0b6298
0b627c  movb RL1,#0x5
0b627e  movb 0xd7f4,RL1
0b6282  jmpr cc_UC,0x0b62b0
0b6284  LAB_0b6284: mov r4,#0x1
0b6286  or 0xd7c8,r4
0b628a  bset 0xfdec.0x5
0b628c  bset 0xfdec.0xc
0b628e  calls 0x0b5d9c
0b6292  calls 0x0b5c0e
0b6296  jmpr cc_UC,0x0b62b0
0b6298  LAB_0b6298: bset 0xfdec.0x5
0b629a  mov r4,#0x1
0b629c  or 0xd7c8,r4
0b62a0  bset 0xfdec.0xb
0b62a2  bset 0xfdec.0xc
0b62a4  movb RL4,#0x80
0b62a8  movb 0xd7fc,RL4
0b62ac  calls 0x0b5b86
0b62b0  LAB_0b62b0: movbz r4,0xd7f6
0b62b4  and r4,#0x8
0b62b8  cmp r4,#0x8
0b62bc  jmpr cc_NE,0x0b630c
0b62be  addb 0xd7f0,0xff1e
0b62c2  movb RL4,0xd7f0
0b62c6  cmpb RL4,#0x0
0b62c8  jmpr cc_UGT,0x0b630c
0b62ca  mov r4,#0x4
0b62cc  or 0xd7c8,r4
0b62d0  bset 0xfdec.0x6
0b62d2  bset 0xfdec.0xb
0b62d4  bset 0xfdec.0xc
0b62d6  movb RL4,#0xf7
0b62da  andb 0xd7f6,RL4
0b62de  movb RL4,#0xfe
0b62e2  andb 0xd7f6,RL4
0b62e6  mov r12,#0xe7a9
0b62ea  mov r13,#0xe7aa
0b62ee  mov r14,#0xe7ab
0b62f2  mov r15,#0x0
0b62f4  calls 0x09aab2
0b62f8  movb RL4,#0xfd
0b62fc  andb 0xd7f6,RL4
0b6300  movb RL4,#0x80
0b6304  movb 0xd7fc,RL4
0b6308  calls 0x0b5b86
0b630c  LAB_0b630c: movbz r4,0xd7f6
0b6310  and r4,#0x10
0b6314  cmp r4,#0x10
0b6318  jmpr cc_NE,0x0b6352
0b631a  addb 0xd7f1,0xff1e
0b631e  movb RL4,0xd7f1
0b6322  cmpb RL4,#0x0
0b6324  jmpr cc_UGT,0x0b6352
0b6326  jb 0xfdfe.0x6,0x0b634a
0b632a  calls 0x09a690
0b632e  bset 0xfdfe.0x4
0b6330  movb RL4,#0x2
0b6332  movb 0xe7ae,RL4
0b6336  movb RL5,#0x3
0b6338  movb 0xe7af,RL5
0b633c  bclr 0xfdfe.0x3
0b633e  movb RL3,#0x1
0b6340  movb 0xe7ac,RL3
0b6344  movb RL2,#0x2
0b6346  movb 0xe7ad,RL2
0b634a  LAB_0b634a: movb RL4,#0xef
0b634e  andb 0xd7f6,RL4
0b6352  LAB_0b6352: movbz r4,0xd7f6
0b6356  and r4,#0x20
0b635a  cmp r4,#0x20
0b635e  jmpr cc_NE,0x0b639e
0b6360  addb 0xd7f2,0xff1e
0b6364  movb RL4,0xd7f2
0b6368  cmpb RL4,#0x0
0b636a  jmpr cc_UGT,0x0b639e
0b636c  bset 0xfdec.0x8
0b636e  bclr 0xfdec.0xa
0b6370  movb RL5,#0xfe
0b6374  andb 0xd7f6,RL5
0b6378  mov r4,#0x2
0b637a  or 0xd7c8,r4
0b637e  bset 0xfdec.0xb
0b6380  bset 0xfdec.0xc
0b6382  movb RL4,#0xfb
0b6386  andb 0xd7f6,RL4
0b638a  movb RL4,#0xdf
0b638e  andb 0xd7f6,RL4
0b6392  movb RL4,#0x80
0b6396  movb 0xd7fc,RL4
0b639a  calls 0x0b5b86
0b639e  LAB_0b639e: movbz r4,0xd7f6
0b63a2  and r4,#0x40
0b63a6  cmp r4,#0x40
0b63aa  jmpr cc_NE,0x0b63c0
0b63ac  addb 0xd7f3,0xff1e
0b63b0  movb RL4,0xd7f3
0b63b4  cmpb RL4,#0x0
0b63b6  jmpr cc_UGT,0x0b63c0
0b63b8  movb RL5,#0xbf
0b63bc  andb 0xd7f6,RL5
0b63c0  LAB_0b63c0: movbz r4,0xd7f6
0b63c4  and r4,#0x1
0b63c6  cmp r4,#0x1
0b63c8  jmpr cc_NE,0x0b6418
0b63ca  movb RL4,0xd7f4
0b63ce  cmpb RL4,#0x3
0b63d0  jmpr cc_EQ,0x0b63d8
0b63d2  cmpb RL4,#0x2
0b63d4  jmpr cc_EQ,0x0b63e6
0b63d6  jmpr cc_UC,0x0b6418
0b63d8  LAB_0b63d8: movb RL4,0xe2c0
0b63dc  cmpb RL4,#0x0
0b63de  jmpr cc_UGT,0x0b6408
0b63e0  cmpb RL4,#0x0
0b63e2  jmpr cc_NE,0x0b6418
0b63e4  jmpr cc_UC,0x0b6402
0b63e6  LAB_0b63e6: movb RL4,0xe2c0
0b63ea  cmpb RL4,0x1c7a
0b63ee  jmpr cc_ULE,0x0b6418
0b63f0  movb RL5,0xd7f1
0b63f4  cmpb RL5,#0x0
0b63f6  jmpr cc_ULE,0x0b6418
0b63f8  movb RL3,#0x10
0b63fc  orb 0xd7f6,RL3
0b6400  jmpr cc_UC,0x0b6418
0b6402  LAB_0b6402: calls 0x0b67ba
0b6406  jmpr cc_UC,0x0b6418
0b6408  LAB_0b6408: movb RL4,#0xfe
0b640c  andb 0xd7f7,RL4
0b6410  movb RL4,#0xfb
0b6414  andb 0xd7f8,RL4
0b6418  LAB_0b6418: movbz r4,0xd7f6
0b641c  and r4,#0x2
0b641e  cmp r4,#0x2
0b6420  jmpr cc_NE,0x0b6444
0b6422  movb RL4,0xd7f4
0b6426  cmpb RL4,#0x2
0b6428  jmpr cc_NE,0x0b6444
0b642a  movb RL5,0xe382
0b642e  cmpb RL5,#0x62
0b6432  jmpr cc_C,0x0b643c
0b6434  movb RL3,#0x8
0b6436  orb 0xd7f6,RL3
0b643a  jmpr cc_UC,0x0b6444
0b643c  LAB_0b643c: movb RL4,#0xf7
0b6440  andb 0xd7f6,RL4
0b6444  LAB_0b6444: movbz r4,0xd7f6
0b6448  and r4,#0x80
0b644c  cmp r4,#0x80
0b6450  jmpr cc_NE,0x0b647e
0b6452  addb 0xd7fe,0xff1e
0b6456  movb RL4,0xd7fe
0b645a  cmpb RL4,#0x0
0b645c  jmpr cc_UGT,0x0b647e
0b645e  movb RL5,#0x7f
0b6462  andb 0xd7f6,RL5
0b6466  jnb 0xfdfe.0x5,0x0b647e
0b646a  bclr 0xfdfe.0x5
0b646c  movb RL3,#0x1
0b646e  movb 0xe7b0,RL3
0b6472  movb RL2,#0x2
0b6474  movb 0xe7b1,RL2
0b6478  mov r12,#0x1
0b647a  calls 0x0e82f0
0b647e  LAB_0b647e: movbz r4,0xd7f7
0b6482  and r4,#0x1
0b6484  cmp r4,#0x1
0b6486  jmpr cc_NE,0x0b648c
0b6488  calls 0x0b67e2
0b648c  LAB_0b648c: movbz r4,0xd7f7
0b6490  and r4,#0x2
0b6492  cmp r4,#0x2
0b6494  jmpr cc_NE,0x0b649a
0b6496  calls 0x0b55b4
0b649a  LAB_0b649a: rets
*/
