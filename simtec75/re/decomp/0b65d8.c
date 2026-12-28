// cool_fan_fault_mask @ 0b65d8  (100 bytes)

/* WARNING: Removing unreachable block (ram,0x0b6614) */
/* Avoids broken fan relays: a fault 0x2C to 0x2F (0xFDA2.12 to .15) is kept in 0xFD46.4 to .7, and
   every fan stage that needs that relay is marked unusable in the second byte of the table 0xE680
   (0b6628, 0b6630). Called by the fan control (0b6538) and at 0d4106 */

void cool_fan_fault_mask(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  
  bVar3 = 0;
  if (((DAT_00fda2 & 0x1000) != 0) || ((DAT_00fd46 & 0x10) != 0)) {
    DAT_00fd46 = DAT_00fd46 | 0x10;
    bVar3 = 1;
  }
  if (((DAT_00fda2 & 0x2000) != 0) || ((DAT_00fd46 & 0x20) != 0)) {
    DAT_00fd46 = DAT_00fd46 | 0x20;
    bVar3 = bVar3 | 2;
  }
  if (((DAT_00fda2 & 0x4000) != 0) || ((DAT_00fd46 & 0x40) != 0)) {
    DAT_00fd46 = DAT_00fd46 | 0x40;
    bVar3 = bVar3 | 4;
  }
  if (((DAT_00fda2 & 0x8000) != 0) || ((DAT_00fd46 & 0x80) != 0)) {
    DAT_00fd46 = DAT_00fd46 | 0x80;
    bVar3 = bVar3 | 8;
  }
  uVar4 = 0;
  uVar2 = (ushort)v_fan_stage_max;
  do {
    uVar1 = uVar4 << 1;
    if (((&v_fan_stage_tab)[uVar1] & bVar3) == 0) {
      (&DAT_00e681)[uVar1] = 0;
    }
    else {
      (&DAT_00e681)[uVar1] = 1;
    }
    uVar4 = uVar4 + 1;
  } while (uVar4 <= uVar2 + 3);
  return;
}


/* ---- disassembly ----
0b65d8  movb RL1,#0x0
0b65da  jb 0xfda2.0xc,0x0b65e2
0b65de  jnb 0xfd46.0x4,0x0b65e6
0b65e2  LAB_0b65e2: bset 0xfd46.0x4
0b65e4  movb RL1,#0x1
0b65e6  LAB_0b65e6: jb 0xfda2.0xd,0x0b65ee
0b65ea  jnb 0xfd46.0x5,0x0b65f2
0b65ee  LAB_0b65ee: bset 0xfd46.0x5
0b65f0  bset r1.0x1
0b65f2  LAB_0b65f2: jb 0xfda2.0xe,0x0b65fa
0b65f6  jnb 0xfd46.0x6,0x0b65fe
0b65fa  LAB_0b65fa: bset 0xfd46.0x6
0b65fc  bset r1.0x2
0b65fe  LAB_0b65fe: jb 0xfda2.0xf,0x0b6606
0b6602  jnb 0xfd46.0x7,0x0b660a
0b6606  LAB_0b6606: bset 0xfd46.0x7
0b6608  bset r1.0x3
0b660a  LAB_0b660a: mov r12,#0x0
0b660c  movbz r14,0xcbc1
0b6610  add r14,#0x3
0b6612  cmp r14,#0x0
0b6614  jmpr cc_C,0x0b663a
0b6616  LAB_0b6616: mov r13,r12
0b6618  shl r13,#0x1
0b661a  movb RL2,[r13+#0xe680]
0b661e  movbz r15,RL2
0b6620  movbz r2,RL1
0b6622  and r15,r2
0b6624  jmpr cc_EQ,0x0b662e
0b6626  movb RL2,#0x1
0b6628  movb [r13+#0xe681],RL2
0b662c  jmpr cc_UC,0x0b6634
0b662e  LAB_0b662e: movb RL2,#0x0
0b6630  movb [r13+#0xe681],RL2
0b6634  LAB_0b6634: add r12,#0x1
0b6636  cmp r14,r12
0b6638  jmpr cc_NC,0x0b6616
0b663a  LAB_0b663a: rets
*/
