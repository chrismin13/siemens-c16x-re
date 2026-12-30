// diag_hist_snap_pack @ 09f742  (134 bytes)

/* Helper (09fac2): packs 13-byte snapshot header (0xE037..0xE043: latest DTC, PATS inhibit
   0xFDFE.4, 32-bit runtime minutes 0xE76E..0xE771, 4 slot flags) before gathering 29-byte slot via
   0x91264 */

void diag_hist_snap_pack(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  
  bVar2 = v_obd_dtc_slot_cnt;
  uVar1 = (ushort)bVar2 * 10 + 0xc3e0;
  DAT_00e037 = (char)((ushort)*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) >> 8);
  DAT_00e038 = (char)*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
  DAT_00e039 = (byte)((ushort)*(undefined2 *)(&DAT_00c3e4 + (ushort)bVar2 * 10) >> 0xc);
  uVar1 = v_imm_sec_flags;
  DAT_00e03a = (char)((uVar1 & 0x10) >> 4);
  DAT_00e03b = 0;
  uVar3 = DAT_00e771;
  DAT_00e03c = uVar3;
  uVar3 = DAT_00e770;
  DAT_00e03d = uVar3;
  uVar3 = DAT_00e76f;
  DAT_00e03e = uVar3;
  uVar3 = v_diag_runtime_min_lo;
  DAT_00e03f = uVar3;
  uVar4 = v_diag_hist_flags;
  DAT_00e040 = (byte)((ushort)uVar4 >> 0xf);
  uVar4 = v_sys_cfg_flags;
  DAT_00e041 = (byte)uVar4 & 1;
  uVar1 = v_sys_cfg_flags;
  DAT_00e042 = (char)((uVar1 & 2) >> 1);
  uVar1 = v_sys_cfg_flags;
  DAT_00e043 = (char)((uVar1 & 4) >> 2);
  return;
}


/* ---- disassembly ----
09f742  mov r13,#0xc3e0
09f746  movbz r4,0xc3d0
09f74a  mov r12,r4
09f74c  shl r12,#0x2
09f74e  add r12,r4
09f750  shl r12,#0x1
09f752  add r13,r12
09f754  mov r4,[r13]
09f756  shr r4,#0x8
09f758  movb 0xe037,RL4
09f75c  mov r4,[r13]
09f75e  movb 0xe038,RL4
09f762  mov r4,[r12+#0xc3e4]
09f766  shr r4,#0xc
09f768  and r4,#0xf
09f76c  movb 0xe039,RL4
09f770  movb RL5,#0x0
09f772  bmov r5.0x0,0xfdfe.0x4
09f776  movb 0xe03a,RL5
09f77a  movb 0xe03b,0xff1c
09f77e  movb RL3,0xe771
09f782  movb 0xe03c,RL3
09f786  movb RL2,0xe770
09f78a  movb 0xe03d,RL2
09f78e  movb RL1,0xe76f
09f792  movb 0xe03e,RL1
09f796  movb RL4,0xe76e
09f79a  movb 0xe03f,RL4
09f79e  movb RL4,#0x0
09f7a0  bmov r4.0x0,0xfdf2.0xf
09f7a4  movb 0xe040,RL4
09f7a8  movb RL4,#0x0
09f7aa  bmov r4.0x0,0xfdf4.0x0
09f7ae  movb 0xe041,RL4
09f7b2  movb RL4,#0x0
09f7b4  bmov r4.0x0,0xfdf4.0x1
09f7b8  movb 0xe042,RL4
09f7bc  movb RL4,#0x0
09f7be  bmov r4.0x0,0xfdf4.0x2
09f7c2  movb 0xe043,RL4
09f7c6  rets
*/
