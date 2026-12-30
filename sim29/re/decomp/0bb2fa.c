// cam_sol_stage_diag @ 0bb2fa  (270 bytes)

/* 100ms intake (bit 2) & exhaust (bit 0) solenoid smart-driver fault check on 0xF870..0xF876 ->
   0bb408/0bb492 (S75 twin 0be6ee) */

void cam_sol_stage_diag(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined1 uVar6;
  
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    cVar1 = DAT_00cc6a;
    DAT_00cc6a = cVar1 + '\x01';
    bVar2 = v_ubatt;
    if (((c_cam_diag_ubatt_min < bVar2) && (uVar3 = v_cam_flags_a, (uVar3 & 0x8000) == 0)) &&
       (cVar1 = DAT_00cc1d, cVar1 == '\0')) {
      uVar6 = 0x10;
      uVar3 = DAT_00f876;
      if ((uVar3 & 4) != 0) {
        uVar3 = DAT_00f870;
        if ((uVar3 & 4) == 0) {
          uVar3 = DAT_00f872;
          if ((uVar3 & 4) == 0) {
            uVar3 = DAT_00f874;
            if ((uVar3 & 4) != 0) {
              uVar6 = 0x14;
              uVar3 = DAT_00f874;
              DAT_00f874 = uVar3 & 0xfffb;
            }
          }
          else {
            uVar6 = 0x12;
            uVar3 = DAT_00f872;
            DAT_00f872 = uVar3 & 0xfffb;
          }
        }
        else {
          uVar6 = 0x11;
          uVar3 = DAT_00f870;
          DAT_00f870 = uVar3 & 0xfffb;
        }
      }
    }
    else {
      uVar6 = 0;
    }
    cam_in_sol_fault_rep(uVar6);
    uVar5 = PSW;
    uVar3 = v_cam_flags_a;
    v_cam_flags_a = uVar3 & 0xefff | ((uVar5 & 0x40) >> 6) << 0xc;
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    cVar1 = DAT_00cd80;
    DAT_00cd80 = cVar1 + '\x01';
    bVar2 = v_ubatt;
    if (((c_cam_diag_ubatt_min < bVar2) && (uVar3 = v_cam_flags_b, (uVar3 & 1) == 0)) &&
       (cVar1 = DAT_00cd33, cVar1 == '\0')) {
      uVar6 = 0x10;
      uVar3 = DAT_00f876;
      if ((uVar3 & 1) != 0) {
        uVar3 = DAT_00f870;
        if ((uVar3 & 1) == 0) {
          uVar3 = DAT_00f872;
          if ((uVar3 & 1) == 0) {
            uVar3 = DAT_00f874;
            if ((uVar3 & 1) != 0) {
              uVar6 = 0x14;
              uVar3 = DAT_00f874;
              DAT_00f874 = uVar3 & 0xfffe;
            }
          }
          else {
            uVar6 = 0x12;
            uVar3 = DAT_00f872;
            DAT_00f872 = uVar3 & 0xfffe;
          }
        }
        else {
          uVar6 = 0x11;
          uVar3 = DAT_00f870;
          DAT_00f870 = uVar3 & 0xfffe;
        }
      }
    }
    else {
      uVar6 = 0;
    }
    cam_ex_sol_fault_rep(uVar6);
    uVar4 = v_cam_flags_a;
    uVar5 = PSW;
    uVar3 = v_cam_flags_a;
    v_cam_flags_a = uVar3 & 0xdfff | ((uVar5 & 0x40) >> 6) << 0xd;
  }
  return;
}


/* ---- disassembly ----
0bb2fa  mov [-r0],r6
0bb2fc  movb RL4,0xcb7e
0bb300  cmpb RL4,#0x0
0bb302  jmpr cc_NE,0x0bb380
0bb304  subb 0xcc6a,0xff1e
0bb308  movb RL5,0xe382
0bb30c  cmpb RL5,0x2146
0bb310  jmpr cc_ULE,0x0bb374
0bb312  jb 0xfd40.0xf,0x0bb374
0bb316  movb RL3,0xcc1d
0bb31a  cmpb RL3,#0x0
0bb31c  jmpr cc_NE,0x0bb374
0bb31e  movb RL6,#0x10
0bb322  mov r4,0xf876
0bb326  and r4,#0x4
0bb328  cmp r4,#0x0
0bb32a  jmpr cc_EQ,0x0bb376
0bb32c  mov r4,0xf870
0bb330  and r4,#0x4
0bb332  cmp r4,#0x0
0bb334  jmpr cc_EQ,0x0bb344
0bb336  movb RL6,#0x11
0bb33a  mov r4,#0xfffb
0bb33e  and 0xf870,r4
0bb342  jmpr cc_UC,0x0bb376
0bb344  LAB_0bb344: mov r4,0xf872
0bb348  and r4,#0x4
0bb34a  cmp r4,#0x0
0bb34c  jmpr cc_EQ,0x0bb35c
0bb34e  movb RL6,#0x12
0bb352  mov r4,#0xfffb
0bb356  and 0xf872,r4
0bb35a  jmpr cc_UC,0x0bb376
0bb35c  LAB_0bb35c: mov r4,0xf874
0bb360  and r4,#0x4
0bb362  cmp r4,#0x0
0bb364  jmpr cc_EQ,0x0bb376
0bb366  movb RL6,#0x14
0bb36a  mov r4,#0xfffb
0bb36e  and 0xf874,r4
0bb372  jmpr cc_UC,0x0bb376
0bb374  LAB_0bb374: movb RL6,#0x0
0bb376  LAB_0bb376: movbz r12,RL6
0bb378  calls 0x0bb408
0bb37c  bmov 0xfd40.0xc,0xff10.0x6
0bb380  LAB_0bb380: movb RL4,0xcc94
0bb384  cmpb RL4,#0x0
0bb386  jmpr cc_NE,0x0bb404
0bb388  subb 0xcd80,0xff1e
0bb38c  movb RL5,0xe382
0bb390  cmpb RL5,0x2146
0bb394  jmpr cc_ULE,0x0bb3f8
0bb396  jb 0xfd42.0x0,0x0bb3f8
0bb39a  movb RL3,0xcd33
0bb39e  cmpb RL3,#0x0
0bb3a0  jmpr cc_NE,0x0bb3f8
0bb3a2  movb RL6,#0x10
0bb3a6  mov r4,0xf876
0bb3aa  and r4,#0x1
0bb3ac  cmp r4,#0x0
0bb3ae  jmpr cc_EQ,0x0bb3fa
0bb3b0  mov r4,0xf870
0bb3b4  and r4,#0x1
0bb3b6  cmp r4,#0x0
0bb3b8  jmpr cc_EQ,0x0bb3c8
0bb3ba  movb RL6,#0x11
0bb3be  mov r4,#0xfffe
0bb3c2  and 0xf870,r4
0bb3c6  jmpr cc_UC,0x0bb3fa
0bb3c8  LAB_0bb3c8: mov r4,0xf872
0bb3cc  and r4,#0x1
0bb3ce  cmp r4,#0x0
0bb3d0  jmpr cc_EQ,0x0bb3e0
0bb3d2  movb RL6,#0x12
0bb3d6  mov r4,#0xfffe
0bb3da  and 0xf872,r4
0bb3de  jmpr cc_UC,0x0bb3fa
0bb3e0  LAB_0bb3e0: mov r4,0xf874
0bb3e4  and r4,#0x1
0bb3e6  cmp r4,#0x0
0bb3e8  jmpr cc_EQ,0x0bb3fa
0bb3ea  movb RL6,#0x14
0bb3ee  mov r4,#0xfffe
0bb3f2  and 0xf874,r4
0bb3f6  jmpr cc_UC,0x0bb3fa
0bb3f8  LAB_0bb3f8: movb RL6,#0x0
0bb3fa  LAB_0bb3fa: movbz r12,RL6
0bb3fc  calls 0x0bb492
0bb400  bmov 0xfd40.0xd,0xff10.0x6
0bb404  LAB_0bb404: mov r6,[r0+]
0bb406  rets
*/
