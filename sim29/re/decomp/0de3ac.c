// diag_ram_dl_exec @ 0de3ac  (150 bytes)

/* KWP flash-loader trampoline: verifies stopped + 4-byte magic at 0x202014 vs 0x93BCA + CRC-16
   (0de442), calls sys_hw_shutdown (0e9a18), sets DPP0=0x80 and jumps to 0x202018 */

undefined2 diag_ram_dl_exec(undefined1 param_1)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  short in_r4;
  undefined2 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  ushort uVar7;
  
  uVar6 = 0;
  uVar7 = v_eng_state_flags;
  if (((uVar7 & 0x100) != 0) && (in_r4 = v_rpm_u16, in_r4 == 0)) {
    cVar1 = v_vss_kmh;
    in_r4 = 0;
    if (cVar1 == '\0') {
      uVar3 = ADDRSEL2;
      ADDRSEL2 = 0x2003;
      uVar7 = 0;
      uVar4 = 0;
      while ((uVar7 < 4 &&
             (uVar2 = (short)&DAT_0f2014 + uVar7,
             cVar1 = *(char *)((uint3)(uVar7 + 0x3bca & 0x3fff) + 0x90000),
             uVar4 = CONCAT11((char)(uVar2 >> 8),cVar1),
             *(char *)((uint3)uVar2 + (uint3)((0xdfeb < uVar7) + 0x20) * 0x10000) == cVar1))) {
        uVar7 = uVar7 + 1;
      }
      if (uVar7 == 4) {
        uVar4 = diag_ram_dl_crc16();
        if ((char)uVar4 == '\0') {
          ADDRSEL2 = uVar3;
          sys_hw_shutdown();
          uVar7 = PSW;
          PSW = uVar7 & 0xf7ff;
          ADDRSEL2 = 0x2003;
          DPP0 = 0x80;
          uVar4 = func_0x202018(param_1);
        }
        else {
          uVar6 = 4;
        }
      }
      else {
        uVar6 = 2;
      }
      uVar5 = (undefined1)((ushort)uVar4 >> 8);
      ADDRSEL2 = uVar3;
      goto LAB_0de436;
    }
  }
  uVar5 = (undefined1)((ushort)in_r4 >> 8);
  uVar6 = 1;
LAB_0de436:
  return CONCAT11(uVar5,uVar6);
}


/* ---- disassembly ----
0de3ac  mov [-r0],r12
0de3ae  mov [-r0],r9
0de3b0  mov [-r0],r8
0de3b2  mov [-r0],r6
0de3b4  movb RL6,#0x0
0de3b6  jnb 0xfd30.0x8,0x0de434
0de3ba  mov r4,0xd198
0de3be  cmp r4,#0x0
0de3c0  jmpr cc_NE,0x0de434
0de3c2  movb RL4,0xe39e
0de3c6  cmpb RL4,#0x0
0de3c8  jmpr cc_NE,0x0de434
0de3ca  mov r8,0xfe1a
0de3ce  mov 0xfe1a,#0x2003
0de3d2  mov r9,#0x0
0de3d4  jmpr cc_UC,0x0de3d8
0de3d6  LAB_0de3d6: add r9,#0x1
0de3d8  LAB_0de3d8: cmp r9,#0x4
0de3da  jmpr cc_NC,0x0de3fe
0de3dc  mov r4,#0x2014
0de3e0  mov r5,#0x20
0de3e4  mov r10,r9
0de3e6  mov r11,#0x0
0de3e8  add r4,r10
0de3ea  addc r5,r11
0de3ec  exts r5, #0x1
0de3ee  movb RL3,[r4]
0de3f0  extp 0x24, #0x2
0de3f4  movb RL4,[r9+#0x3bca]
0de3f8  nop
0de3fa  cmpb RL3,RL4
0de3fc  jmpr cc_EQ,0x0de3d6
0de3fe  LAB_0de3fe: cmp r9,#0x4
0de400  jmpr cc_NE,0x0de42c
0de402  calls 0x0de442
0de406  cmpb RL4,#0x0
0de408  jmpr cc_NE,0x0de428
0de40a  mov 0xfe1a,r8
0de40e  calls 0x0e9a18
0de412  bclr 0xff10.0xb
0de414  mov 0xfe1a,#0x2003
0de418  mov 0xfe00,#0x80
0de41c  movb RL4,[r0+#0x6]
0de420  movbz r12,RL4
0de422  calls 0x202018
0de426  jmpr cc_UC,0x0de42e
0de428  LAB_0de428: movb RL6,#0x4
0de42a  jmpr cc_UC,0x0de42e
0de42c  LAB_0de42c: movb RL6,#0x2
0de42e  LAB_0de42e: mov 0xfe1a,r8
0de432  jmpr cc_UC,0x0de436
0de434  LAB_0de434: movb RL6,#0x1
0de436  LAB_0de436: movb RL4,RL6
0de438  mov r6,[r0+]
0de43a  mov r8,[r0+]
0de43c  mov r9,[r0+]
0de43e  add r0,#0x2
0de440  rets
*/
