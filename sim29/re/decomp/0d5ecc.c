// thr_adapt_rollback @ 0d5ecc  (126 bytes)

/* Helper (0d5212): restores saved stops 0xE4CC..0xE4D2 -> NVM 0xE784..0xE78A and applies lower-stop
   margin 0xF2128 -> 0xE780/2 when 0xFD7C.1 set */

void thr_adapt_rollback(void)

{
  undefined2 uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  uVar4 = DAT_00fd7c;
  if ((uVar4 & 2) != 0) {
    uVar1 = DAT_00e4d0;
    sys_ram_csum_write_u16(0xe788,uVar1);
    uVar1 = DAT_00e4d2;
    sys_ram_csum_write_u16(0xe78a,uVar1);
    uVar1 = DAT_00e4cc;
    sys_ram_csum_write_u16(0xe784,uVar1);
    uVar1 = DAT_00e4ce;
    sys_ram_csum_write_u16(0xe786,uVar1);
    sVar3 = DAT_00e784;
    uVar4 = sVar3 + DAT_0f2128;
    if (0x3ff < uVar4) {
      uVar4 = 0x3ff;
    }
    uVar2 = DAT_00e786;
    if (uVar2 < DAT_0f2128) {
      sVar3 = 0;
    }
    else {
      sVar3 = DAT_00e786;
      sVar3 = sVar3 - DAT_0f2128;
    }
    sys_ram_csum_write_u16(0xe780,uVar4);
    sys_ram_csum_write_u16(0xe782,sVar3);
    uVar4 = DAT_00fd7c;
    DAT_00fd7c = uVar4 & 0xfffd;
  }
  return;
}


/* ---- disassembly ----
0d5ecc  mov [-r0],r9
0d5ece  mov [-r0],r8
0d5ed0  jnb 0xfd7c.0x1,0x0d5f44
0d5ed4  mov r12,#0xe788
0d5ed8  mov r13,0xe4d0
0d5edc  calls 0x09aa3e
0d5ee0  mov r12,#0xe78a
0d5ee4  mov r13,0xe4d2
0d5ee8  calls 0x09aa3e
0d5eec  mov r12,#0xe784
0d5ef0  mov r13,0xe4cc
0d5ef4  calls 0x09aa3e
0d5ef8  mov r12,#0xe786
0d5efc  mov r13,0xe4ce
0d5f00  calls 0x09aa3e
0d5f04  mov r4,0xe784
0d5f08  add r4,0x2128
0d5f0c  mov r9,r4
0d5f0e  cmp r4,#0x3ff
0d5f12  jmpr cc_ULE,0x0d5f18
0d5f14  mov r9,#0x3ff
0d5f18  LAB_0d5f18: mov r4,0xe786
0d5f1c  cmp r4,0x2128
0d5f20  jmpr cc_NC,0x0d5f26
0d5f22  mov r8,#0x0
0d5f24  jmpr cc_UC,0x0d5f2e
0d5f26  LAB_0d5f26: mov r8,0xe786
0d5f2a  sub r8,0x2128
0d5f2e  LAB_0d5f2e: mov r12,#0xe780
0d5f32  mov r13,r9
0d5f34  calls 0x09aa3e
0d5f38  mov r12,#0xe782
0d5f3c  mov r13,r8
0d5f3e  calls 0x09aa3e
0d5f42  bclr 0xfd7c.0x1
0d5f44  LAB_0d5f44: mov r8,[r0+]
0d5f46  mov r9,[r0+]
0d5f48  rets
*/
