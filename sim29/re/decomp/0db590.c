// obd_vid_diag_report @ 0db590  (86 bytes)

/* reports VID configuration/checksum OBD fault DTC 0x41 via 0ae4fc (0x72 missing, 0x71 bad sum,
   0xB0 valid) when c_vid_enable (0xF225C) != 0 */

void obd_vid_diag_report(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar1 = v_vid_o2_flags;
  v_vid_o2_flags = uVar1 & 0xff7f | ((uVar2 & 0x40) >> 6) << 7;
  if (c_vid_enable == '\0') {
    uVar3 = 0;
  }
  else {
    uVar3 = 0x20;
    uVar1 = v_vid_o2_flags;
    if ((uVar1 & 0x80) == 0) {
      uVar1 = v_vid_o2_flags;
      if ((uVar1 & 4) == 0) {
        uVar3 = 0x72;
      }
      else {
        uVar1 = v_vid_o2_flags;
        if ((uVar1 & 8) == 0) {
          uVar3 = 0x71;
        }
        else {
          uVar3 = 0xb0;
        }
      }
    }
  }
  obd_fault_report_imm(0x41,uVar3,1);
  uVar3 = v_vid_o2_flags;
  uVar2 = PSW;
  uVar1 = v_vid_o2_flags;
  v_vid_o2_flags = uVar1 & 0xff7f | ((uVar2 & 0x40) >> 6) << 7;
  return;
}


/* ---- disassembly ----
0db590  mov [-r0],r9
0db592  mov r4,0x65a6
0db596  mov r5,[r4]
0db598  shr r5,#0x8
0db59a  and r5,#0x1
0db59c  cmp r5,#0x0
0db59e  bmovn 0xff10.0x6,0xff10.0x3
0db5a2  bmov 0xfd88.0x7,0xff10.0x6
0db5a6  movb RL4,0x225c
0db5aa  cmpb RL4,#0x0
0db5ac  jmpr cc_EQ,0x0db5d0
0db5ae  mov r9,#0x20
0db5b2  jb 0xfd88.0x7,0x0db5d2
0db5b6  jnb 0xfd88.0x2,0x0db5ca
0db5ba  jnb 0xfd88.0x3,0x0db5c4
0db5be  mov r9,#0xb0
0db5c2  jmpr cc_UC,0x0db5d2
0db5c4  LAB_0db5c4: mov r9,#0x71
0db5c8  jmpr cc_UC,0x0db5d2
0db5ca  LAB_0db5ca: mov r9,#0x72
0db5ce  jmpr cc_UC,0x0db5d2
0db5d0  LAB_0db5d0: mov r9,#0x0
0db5d2  LAB_0db5d2: mov r12,#0x41
0db5d6  mov r13,r9
0db5d8  mov r14,#0x1
0db5da  calls 0x0ae4fc
0db5de  bmov 0xfd88.0x7,0xff10.0x6
0db5e2  mov r9,[r0+]
0db5e4  rets
*/
