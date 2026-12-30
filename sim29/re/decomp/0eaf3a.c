// cam_ex_isr_cc29 @ 0eaf3a  (228 bytes)

/* vec 0x44 CC29IC (P7.5, bank 0xFBB6): exhaust cam ISR; T8 stamp 0xF97A/C, tooth+36 mod 72 ->
   0xF56A, fine angle 0xF97E (1/16 tooth = 0.625 degCA), sets 0xFDA6.3 */

void cam_ex_isr_cc29(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 *puVar3;
  ushort uVar4;
  short sVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  short sVar8;
  ushort uVar9;
  undefined2 in_MDH;
  undefined2 in_MDL;
  
  uVar4 = v_cam_crk_flags;
  if ((uVar4 & 0x200) == 0) {
    uVar9 = P7;
    uVar4 = v_cam_crk_flags;
    v_cam_crk_flags = uVar4 & 0xffef | ((uVar9 & 0x20) >> 5) << 4;
    sVar8 = DAT_00f980;
    DAT_00f980 = sVar8 + 1;
    sVar8 = v_sys_t8_ovf;
    uVar4 = CC29;
    if (((uVar4 & 0x8000) != 0) && (uVar9 = T8, (uVar9 & 0x8000) == 0)) {
      do {
        uVar9 = CC2IC;
      } while ((uVar9 & 0x80) != 0);
      sVar8 = v_sys_t8_ovf;
      sVar8 = sVar8 + -1;
    }
    DAT_00f97a = uVar4;
    DAT_00f97c = sVar8;
    sVar5 = CC15;
    sVar8 = v_crk_prev_stamp;
    uVar9 = sVar5 - sVar8;
    sVar8 = CC15;
    if ((sVar5 == sVar8) && (0x4b < uVar9)) {
      v_crk_tooth_per_sh = uVar9;
    }
    else {
      uVar9 = v_crk_tooth_per_sh;
    }
    puVar6 = (undefined1 *)T7;
    sVar8 = CC15;
    sVar8 = uVar4 - sVar8;
    if (sVar8 < 0) {
      sVar8 = sVar8 + uVar9;
      puVar3 = (undefined1 *)T7;
      if ((puVar6 == puVar3) && (bVar1 = puVar6 == (undefined1 *)0x0, puVar6 = puVar6 + -1, bVar1))
      {
        puVar6 = (undefined1 *)0x47;
      }
    }
    if (puVar6 == (undefined1 *)0x0) {
      puVar6 = (undefined1 *)0x48;
    }
    DAT_00f976 = sVar8;
    DAT_00f978 = uVar9;
    bVar2 = (char)puVar6 + 0x24;
    puVar7 = (undefined1 *)CONCAT11((char)((ushort)puVar6 >> 8),bVar2);
    if (0x48 < bVar2) {
      puVar7 = (undefined1 *)CONCAT11((char)((ushort)puVar6 >> 8),(char)puVar6 + -0x24);
    }
    v_cam_ex_tooth = (byte)puVar7;
    uVar4 = v_cam_crk_flags;
    v_cam_crk_flags = uVar4 | 8;
    *(undefined2 *)(puVar7 + -2) = 0;
    *(undefined2 *)(puVar7 + -4) = in_MDH;
    *(undefined2 *)(puVar7 + -6) = in_MDL;
    uVar4 = DAT_00f976;
    uVar9 = DAT_00f978;
    v_cam_ex_angle =
         (ushort)v_cam_ex_tooth * 0x10 + (short)(CONCAT22(uVar4 >> 0xc,uVar4 << 4) / (uint)uVar9);
  }
  return;
}


/* ---- disassembly ----
0eaf3a  scxt 0xfe10,#0xfbb6
0eaf3e  nop
0eaf40  scxt 0xff0e,#0x0
0eaf44  push 0xfe0c
0eaf46  push 0xfe0e
0eaf48  jb 0xfda6.0x9,0x0eb014
0eaf4c  bmov 0xfda6.0x4,0xffd0.0x5
0eaf50  sub 0xf980,0xff1e
0eaf54  mov r2,0xf7c8
0eaf58  mov r1,0xfe7a
0eaf5c  jnb r1.0xf,0x0eaf76
0eaf60  mov r3,0xf052
0eaf64  jb r3.0xf,0x0eaf76
0eaf68  LAB_0eaf68: extr #0x1
0eaf6a  jb 0xff7c.0x7,0x0eaf68
0eaf6e  mov r2,0xf7c8
0eaf72  add r2,0xff1e
0eaf76  LAB_0eaf76: mov 0xf97a,r1
0eaf7a  mov 0xf97c,r2
0eaf7e  mov r4,0xfe9e
0eaf82  mov r2,r4
0eaf84  nop
0eaf86  nop
0eaf88  sub r2,0xd508
0eaf8c  sub r4,0xfe9e
0eaf90  jmpr cc_NE,0x0eaf9e
0eaf92  cmp r2,#0x4c
0eaf96  jmpr cc_C,0x0eaf9e
0eaf98  mov 0xf984,r2
0eaf9c  jmpr cc_UC,0x0eafa2
0eaf9e  LAB_0eaf9e: mov r2,0xf984
0eafa2  LAB_0eafa2: mov r0,0xf050
0eafa6  sub r1,0xfe9e
0eafaa  jmpr cc_NN,0x0eafbc
0eafac  add r1,r2
0eafae  cmp r0,0xf050
0eafb2  jmpr cc_NE,0x0eafbc
0eafb4  sub r0,#0x1
0eafb6  jmpr cc_NC,0x0eafbc
0eafb8  mov r0,#0x47
0eafbc  LAB_0eafbc: cmp r0,#0x0
0eafbe  jmpr cc_NE,0x0eafc4
0eafc0  mov r0,#0x48
0eafc4  LAB_0eafc4: mov 0xf976,r1
0eafc8  mov 0xf978,r2
0eafcc  addb RL0,#0x24
0eafd0  cmpb RL0,#0x48
0eafd4  jmpr cc_ULE,0x0eafda
0eafd6  subb RL0,#0x48
0eafda  LAB_0eafda: movb 0xf56a,RL0
0eafde  bset 0xfda6.0x3
0eafe0  scxt 0xff0e,#0x0
0eafe4  push 0xfe0c
0eafe6  push 0xfe0e
0eafe8  mov r4,0xf976
0eafec  mov r2,r4
0eafee  shl r4,#0x4
0eaff0  shr r2,#0xc
0eaff2  mov 0xfe0c,r2
0eaff6  mov 0xfe0e,r4
0eaffa  mov r4,0xf978
0eaffe  divlu r4
0eb000  movbz r4,0xf56a
0eb004  shl r4,#0x4
0eb006  add r4,0xfe0e
0eb00a  mov 0xf97e,r4
0eb00e  pop 0xfe0e
0eb010  pop 0xfe0c
0eb012  pop 0xff0e
0eb014  LAB_0eb014: pop 0xfe0e
0eb016  pop 0xfe0c
0eb018  pop 0xff0e
0eb01a  pop 0xfe10
0eb01c  reti
*/
