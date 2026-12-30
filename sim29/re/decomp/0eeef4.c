// drv_trap6c_vss_sum @ 0eeef4  (94 bytes)

/* vec 0x6C TRAP 0x6C (bank 0xFC36): sums last 0xF427 32-bit VSS periods from 0xF744[] into
   saturating 32-bit 0xF740:0xF742 */

void drv_trap6c_vss_sum(void)

{
  ushort uVar1;
  ushort uVar2;
  bool bVar3;
  ushort uVar4;
  undefined1 *puVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  short unaff_r8;
  
  uVar7 = PSW;
  PSW = uVar7 & 0x7ff | 0xe800;
  uVar7 = 0;
  uVar8 = 0;
  if (unaff_r8 == 0) {
    puVar5 = (undefined1 *)0x1c;
  }
  else {
    puVar5 = (undefined1 *)(unaff_r8 + -4);
  }
  uVar6 = (ushort)DAT_00f427;
  do {
    if (uVar6 == 0) {
LAB_0eef46:
      v_vss_period_sum = uVar7;
      DAT_00f742 = uVar8;
      return;
    }
    uVar4 = *(ushort *)((int3)&v_vss_period_ring + ZEXT23(puVar5 + 2));
    uVar1 = (ushort)CARRY2(uVar7,*(ushort *)((int3)&v_vss_period_ring + ZEXT23(puVar5)));
    uVar7 = uVar7 + *(ushort *)((int3)&v_vss_period_ring + ZEXT23(puVar5));
    uVar2 = uVar8 + uVar4;
    bVar3 = CARRY2(uVar8,uVar4);
    uVar8 = uVar8 + uVar4 + uVar1;
    if (bVar3 || CARRY2(uVar2,uVar1)) {
      uVar7 = 0xffff;
      uVar8 = 0xffff;
      goto LAB_0eef46;
    }
    if (puVar5 == (undefined1 *)0x0) {
      puVar5 = (undefined1 *)0x1c;
    }
    else {
      puVar5 = puVar5 + -4;
    }
    uVar6 = uVar6 - 1;
  } while( true );
}


/* ---- disassembly ----
0eeef4  bfldh 0xff10,#0xf8,#0xe8
0eeef8  scxt 0xfe10,#0xfc36
0eeefc  nop
0eeefe  mov r3,0xff1c
0eef02  mov r4,0xff1c
0eef06  mov r0,r8
0eef08  cmp r0,#0x0
0eef0a  jmpr cc_EQ,0x0eef10
0eef0c  sub r0,#0x4
0eef0e  jmpr cc_UC,0x0eef14
0eef10  LAB_0eef10: mov r0,#0x1c
0eef14  LAB_0eef14: movbz r1,0xf427
0eef18  LAB_0eef18: jmpr cc_EQ,0x0eef46
0eef1a  mov r11,r0
0eef1c  mov r9,[r11+#0xf744]
0eef20  add r11,#0x2
0eef22  mov r10,[r11+#0xf744]
0eef26  add r3,r9
0eef28  addc r4,r10
0eef2a  jmpr cc_C,0x0eef3e
0eef2c  cmp r0,#0x0
0eef2e  jmpr cc_EQ,0x0eef34
0eef30  sub r0,#0x4
0eef32  jmpr cc_UC,0x0eef38
0eef34  LAB_0eef34: mov r0,#0x1c
0eef38  LAB_0eef38: add r1,0xff1e
0eef3c  jmpr cc_UC,0x0eef18
0eef3e  LAB_0eef3e: mov r3,0xff1e
0eef42  mov r4,0xff1e
0eef46  LAB_0eef46: mov 0xf740,r3
0eef4a  mov 0xf742,r4
0eef4e  pop 0xfe10
0eef50  reti
*/
