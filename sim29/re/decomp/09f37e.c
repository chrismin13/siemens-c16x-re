// diag_proc_fault_100ms @ 09f37e  (204 bytes)

/* WARNING: Removing unreachable block (ram,0x09f3ae) */
/* 100 ms Q2 (task 0x27 0d29d4) ECM internal processor/watchdog fault monitor: checks reset/WDM
   flags 0xFD94.3 & 0xFD98.6, reports DTC 0x54 (P0606) via 0ae28c -> 0xFDF2.3 */

void diag_proc_fault_100ms(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  byte bVar6;
  
  uVar2 = v_baro_hist_flags;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = v_baro_hist_flags;
    v_baro_hist_flags = uVar2 | 0x80;
  }
  else {
    bVar6 = 0x10;
    uVar2 = DAT_00fd94;
    if (((uVar2 & 8) != 0) || (uVar2 = DAT_00fd98, (uVar2 & 0x40) != 0)) {
      uVar2 = DAT_00fd94;
      uVar4 = DAT_00fd98;
      uVar3 = DAT_00fd94;
      DAT_00fd94 = uVar3 & 0xfff7;
      uVar3 = DAT_00fd98;
      DAT_00fd98 = uVar3 & 0xffbf;
      bVar6 = 0x10;
      if ((uVar2 & 8) != 0) {
        bVar6 = 0x12;
      }
      if ((uVar4 & 0x40) != 0) {
        bVar6 = bVar6 | 4;
      }
    }
    sVar1 = (short)(bVar6 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_092664 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092664 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if ((sVar1 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092664 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((bVar6 & 0xf) != 0)))) {
      obd_fault_report_deb(0x54,bVar6,DAT_0f1741,DAT_0f1797,1);
      uVar5 = PSW;
    }
    uVar5 = PSW;
    uVar2 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar5 = v_diag_hist_flags;
    uVar3 = PSW;
    uVar2 = v_diag_hist_flags;
    v_diag_hist_flags = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
    uVar2 = v_baro_hist_flags;
    v_baro_hist_flags = uVar2 & 0xff7f;
  }
  return;
}


/* ---- disassembly ----
09f37e  mov [-r0],r7
09f380  mov [-r0],r6
09f382  jnb 0xfd1c.0x7,0x09f442
09f386  movb RL6,#0x10
09f38a  jb 0xfd94.0x3,0x09f392
09f38e  jnb 0xfd98.0x6,0x09f3c8
09f392  LAB_09f392: movb RL7,#0x0
09f394  jnb 0xfd94.0x3,0x09f39a
09f398  movb RL7,#0x4
09f39a  LAB_09f39a: jnb 0xfd98.0x6,0x09f3a2
09f39e  orb RL7,#0x10
09f3a2  LAB_09f3a2: bclr 0xfd94.0x3
09f3a4  bclr 0xfd98.0x6
09f3a6  movbz r4,RL7
09f3a8  and r4,#0x1
09f3aa  cmp r4,#0x0
09f3ac  jmpr cc_EQ,0x09f3b2
09f3ae  movb RL6,#0x11
09f3b2  LAB_09f3b2: movbz r4,RL7
09f3b4  and r4,#0x4
09f3b6  cmp r4,#0x0
09f3b8  jmpr cc_EQ,0x09f3bc
09f3ba  orb RL6,#0x2
09f3bc  LAB_09f3bc: movbz r4,RL7
09f3be  and r4,#0x10
09f3c2  cmp r4,#0x0
09f3c4  jmpr cc_EQ,0x09f3c8
09f3c6  orb RL6,#0x4
09f3c8  LAB_09f3c8: movbz r4,RL6
09f3ca  and r4,#0x10
09f3ce  ashr r4,#0x4
09f3d0  mov r5,0x6664
09f3d4  and r4,#0x1
09f3d6  shl r4,#0x4
09f3d8  mov r2,[r5]
09f3da  and r2,#0xffef
09f3de  or r2,r4
09f3e0  shr r4,#0x4
09f3e2  mov [r5],r2
09f3e4  cmp r4,#0x0
09f3e6  jmpr cc_EQ,0x09f428
09f3e8  jmpr cc_UC,0x09f3ea
09f3ea  LAB_09f3ea: mov r4,0x6664
09f3ee  mov r5,[r4]
09f3f0  jnb r5.0x9,0x09f406
09f3f4  jmpr cc_UC,0x09f3f6
09f3f6  LAB_09f3f6: movbz r4,RL6
09f3f8  and r4,#0xf
09f3fc  cmp r4,#0x0
09f3fe  jmpr cc_NE,0x09f406
09f400  jmpr cc_UC,0x09f402
09f402  LAB_09f402: movb RL4,#0x0
09f404  jmpr cc_UC,0x09f424
09f406  LAB_09f406: mov r4,#0x1
09f408  mov [-r0],r4
09f40a  mov r12,#0x54
09f40e  movbz r13,RL6
09f410  movbz r14,0x1741
09f414  movbz r15,0x1797
09f418  calls 0x0ae28c
09f41c  add r0,#0x2
09f41e  movb RL4,#0x0
09f420  bmov r4.0x0,0xff10.0x6
09f424  LAB_09f424: movbs r4,RL4
09f426  jmpr cc_UC,0x09f434
09f428  LAB_09f428: mov r4,0x6664
09f42c  mov r5,[r4]
09f42e  shr r5,#0x8
09f430  and r5,#0x1
09f432  mov r4,r5
09f434  LAB_09f434: cmp r4,#0x0
09f436  bmovn 0xff10.0x6,0xff10.0x3
09f43a  bmov 0xfdf2.0x3,0xff10.0x6
09f43e  bclr 0xfd1c.0x7
09f440  jmpr cc_UC,0x09f444
09f442  LAB_09f442: bset 0xfd1c.0x7
09f444  LAB_09f444: mov r6,[r0+]
09f446  mov r7,[r0+]
09f448  rets
*/
