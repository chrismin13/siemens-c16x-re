// nvm_cal_ram_to_flash @ 099cd6  (332 bytes)

/* Reprograms flash 0x0F0000..0x0FF7FF and 0x0FFFF0..0x0FFFFF from ext RAM 0x050000+ in 136-byte
   chunks via buffer 0xC170 and bootloader flash-program API 0x0020E (magic 'S' AC CA 35, status
   0xFD0A.0) */

short nvm_cal_ram_to_flash(void)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort local_a;
  short sVar6;
  
  uVar3 = 0;
  uVar4 = 5;
  local_a = 0;
  sVar6 = 0xf;
  DAT_00c046 = 0x53;
  DAT_00c047 = 0xac;
  DAT_00c048 = 0xca;
  DAT_00c049 = 0x35;
  __atomic(2);
  ADDRSEL2 = 0x504;
  uVar5 = DAT_00fd0a;
  DAT_00fd0a = uVar5 | 1;
  while ((sVar2 = uVar3 + 0x801, uVar4 < 5 || uVar4 == 5 && uVar3 < 0xf7ff &&
         (uVar5 = DAT_00fd0a, (uVar5 & 1) != 0))) {
    uVar5 = 0;
    while ((uVar5 < 0x88 && (uVar4 < 5 || uVar4 == 5 && uVar3 < 0xf7ff))) {
      (&v_kwp_tx_buf)[uVar5] = *(undefined1 *)((uint3)uVar3 + (uint3)uVar4 * 0x10000);
      uVar4 = uVar4 + (0xfffe < uVar3);
      uVar3 = uVar3 + 1;
      uVar5 = uVar5 + 1;
    }
    DAT_00c090 = local_a;
    DAT_00c092 = sVar6;
    DAT_00c096 = uVar5;
    DAT_00c094 = 0xc170;
    DAT_00c04a = 0x20;
    sys_call_far_r4r5(sVar6);
    bVar1 = CARRY2(local_a,uVar5);
    local_a = local_a + uVar5;
    sVar6 = sVar6 + (ushort)bVar1;
  }
  uVar4 = DAT_00fd0a;
  if ((uVar4 & 1) != 0) {
    uVar4 = 0;
    do {
      (&v_kwp_tx_buf)[uVar4] =
           *(undefined1 *)((uint3)(uVar4 - 0x10) + (uint3)((0xf < uVar4) + 0x105) * 0x10000);
      uVar4 = uVar4 + 1;
    } while (uVar4 < 0x10);
    DAT_00c096 = 0x10;
    DAT_00c090 = 0xfff0;
    DAT_00c092 = 0xf;
    DAT_00c094 = 0xc170;
    DAT_00c04a = 0x20;
    sVar2 = sys_call_far_r4r5(sVar6);
  }
  DAT_00c049 = 0;
  DAT_00c048 = 0;
  DAT_00c047 = 0;
  DAT_00c046 = 0;
  __atomic(2);
  ADDRSEL2 = 0xf04;
  return sVar2;
}


/* ---- disassembly ----
099cd6  mov [-r0],r9
099cd8  mov [-r0],r8
099cda  mov [-r0],r7
099cdc  sub r0,#0x4
099cde  mov r7,#0x0
099ce0  mov r8,#0x5
099ce2  mov r4,#0x0
099ce4  mov r5,#0xf
099ce6  mov [r0],r4
099ce8  mov [r0+#0x2],r5
099cec  movb RL4,#0x53
099cf0  movb 0xc046,RL4
099cf4  movb RL5,#0xac
099cf8  movb 0xc047,RL5
099cfc  movb RL3,#0xca
099d00  movb 0xc048,RL3
099d04  movb RL2,#0x35
099d08  movb 0xc049,RL2
099d0c  atomic #0x2
099d0e  mov 0xfe1a,#0x504
099d12  nop
099d14  bset 0xfd0a.0x0
099d16  jmpr cc_UC,0x099d90
099d18  LAB_099d18: mov r9,#0x0
099d1a  jmpr cc_UC,0x099d30
099d1c  LAB_099d1c: mov r4,r7
099d1e  mov r5,r8
099d20  add r7,#0x1
099d22  addc r8,#0x0
099d24  exts r5, #0x1
099d26  movb RL3,[r4]
099d28  mov r4,r9
099d2a  add r9,#0x1
099d2c  movb [r4+#0xc170],RL3
099d30  LAB_099d30: cmp r9,#0x88
099d34  jmpr cc_NC,0x099d46
099d36  mov r4,r7
099d38  mov r5,r8
099d3a  mov r10,#0xf7ff
099d3e  mov r11,#0x5
099d40  sub r4,r10
099d42  subc r5,r11
099d44  jmpr cc_C,0x099d1c
099d46  LAB_099d46: mov r4,[r0]
099d48  mov r5,[r0+#0x2]
099d4c  mov 0xc090,r4
099d50  mov 0xc092,r5
099d54  mov 0xc096,r9
099d58  mov r2,#0xc170
099d5c  mov 0xc094,r2
099d60  movb RL4,#0x20
099d64  movb 0xc04a,RL4
099d68  extp 0x0, #0x1
099d6c  mov r4,0x20e
099d70  extp 0x0, #0x1
099d74  mov r5,0x210
099d78  calls 0x0df536
099d7c  mov r4,r9
099d7e  mov r5,#0x0
099d80  mov r10,[r0]
099d82  mov r11,[r0+#0x2]
099d86  add r10,r4
099d88  addc r11,r5
099d8a  mov [r0],r10
099d8c  mov [r0+#0x2],r11
099d90  LAB_099d90: mov r4,r7
099d92  mov r5,r8
099d94  mov r10,#0xf7ff
099d98  mov r11,#0x5
099d9a  sub r4,r10
099d9c  subc r5,r11
099d9e  jmpr cc_NC,0x099da4
099da0  jb 0xfd0a.0x0,0x099d18
099da4  LAB_099da4: jnb 0xfd0a.0x0,0x099e00
099da8  mov r9,#0x0
099daa  LAB_099daa: mov r4,r9
099dac  mov r5,#0x0
099dae  add r4,#0xfff0
099db2  addc r5,#0x105
099db6  exts r5, #0x1
099db8  movb RL3,[r4]
099dba  movb [r9+#0xc170],RL3
099dbe  add r9,#0x1
099dc0  cmp r9,#0x10
099dc4  jmpr cc_C,0x099daa
099dc6  mov r4,#0x10
099dca  mov 0xc096,r4
099dce  mov r4,#0xfff0
099dd2  mov r5,#0xf
099dd4  mov 0xc090,r4
099dd8  mov 0xc092,r5
099ddc  mov r2,#0xc170
099de0  mov 0xc094,r2
099de4  movb RL4,#0x20
099de8  movb 0xc04a,RL4
099dec  extp 0x0, #0x1
099df0  mov r4,0x20e
099df4  extp 0x0, #0x1
099df8  mov r5,0x210
099dfc  calls 0x0df536
099e00  LAB_099e00: movb 0xc049,0xff1c
099e04  movb 0xc048,0xff1c
099e08  movb 0xc047,0xff1c
099e0c  movb 0xc046,0xff1c
099e10  atomic #0x2
099e12  mov 0xfe1a,#0xf04
099e16  nop
099e18  add r0,#0x4
099e1a  mov r7,[r0+]
099e1c  mov r8,[r0+]
099e1e  mov r9,[r0+]
099e20  rets
*/
