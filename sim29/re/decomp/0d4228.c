// fuel_hotsoak_detect_100ms @ 0d4228  (224 bytes)

/* 100 ms (0d3c8a) hot-soak / vapor-lock detector: monitors KL15-off heat-soak timer 0xD2AE
   (0xF1ED6) and ECT/IAT rise above stop values 0xC284/0xC285 -> sets 0xFDF8.4 */

void fuel_hotsoak_detect_100ms(void)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  
  uVar4 = v_eng_state_flags;
  if ((uVar4 & 0x100) != 0) {
    uVar4 = DAT_00fdaa;
    if ((uVar4 & 0x1000) == 0) {
      bVar1 = v_iat_at_stop;
      if ((((DAT_0f2011 < bVar1) && (bVar1 = v_ect_at_stop, DAT_0f1f5a < bVar1)) &&
          (uVar4 = DAT_00fdf8, (uVar4 & 0x10) == 0)) &&
         ((uVar4 = DAT_00fd76, (uVar4 & 0x100) == 0 && (uVar4 = DAT_00fd76, (uVar4 & 0x200) != 0))))
      {
        DAT_00d2ae = DAT_0f1ed6;
        uVar4 = DAT_00fd76;
        DAT_00fd76 = uVar4 | 0x100;
      }
      else {
        sVar3 = DAT_00d2ae;
        if ((sVar3 == 0) || (uVar4 = DAT_00fdf8, (uVar4 & 0x10) != 0)) {
          uVar4 = DAT_00fd76;
          DAT_00fd76 = uVar4 & 0xffef;
          DAT_00d2ae = 0;
        }
        else {
          uVar4 = DAT_00fd76;
          DAT_00fd76 = uVar4 | 0x10;
          DAT_00d2ae = sVar3 + -1;
        }
      }
    }
    else {
      uVar4 = DAT_00fd76;
      DAT_00fd76 = uVar4 & 0xfeff;
      uVar4 = DAT_00fd76;
      DAT_00fd76 = uVar4 & 0xffef;
      DAT_00d2ae = 0;
    }
    bVar1 = v_air_port_temp_cyl;
    if (DAT_0f2012 < bVar1) {
      bVar2 = v_iat_at_stop;
      uVar4 = lib_s16_max0(((ushort)bVar1 - (ushort)bVar2) + 0x40);
      if (DAT_0f2002 < uVar4) {
        uVar4 = DAT_00fd76;
        DAT_00fd76 = uVar4 | 0x40;
      }
    }
    bVar1 = v_ect;
    if (DAT_0f1f5b < bVar1) {
      bVar2 = v_ect_at_stop;
      uVar4 = lib_s16_max0(((ushort)bVar1 - (ushort)bVar2) + 0x40);
      if (DAT_0f1f3f < uVar4) {
        uVar4 = DAT_00fd76;
        DAT_00fd76 = uVar4 | 0x80;
      }
    }
    bVar1 = v_ect;
    if (bVar1 < DAT_0f1f56) {
      uVar4 = DAT_00fd76;
      DAT_00fd76 = uVar4 & 0xff7f;
    }
    bVar1 = v_air_port_temp_cyl;
    if (bVar1 < DAT_0f200f) {
      uVar4 = DAT_00fd76;
      DAT_00fd76 = uVar4 & 0xffbf;
    }
    uVar4 = DAT_00fd76;
    if (((uVar4 & 0x80) != 0) && (uVar4 = DAT_00fd76, (uVar4 & 0x40) != 0)) {
      uVar4 = DAT_00fdf8;
      DAT_00fdf8 = uVar4 | 0x10;
    }
    bVar1 = v_ect;
    if ((bVar1 < DAT_0f1f56) && (bVar1 = v_air_port_temp_cyl, bVar1 < DAT_0f200f)) {
      uVar4 = DAT_00fdf8;
      DAT_00fdf8 = uVar4 & 0xffef;
    }
  }
  return;
}


/* ---- disassembly ----
0d4228  jb 0xfd30.0x8,0x0d4230
0d422c  jmpa cc_UC,0x0d4306
0d4230  LAB_0d4230: jb 0xfdaa.0xc,0x0d427e
0d4234  movb RL4,0xc285
0d4238  cmpb RL4,0x2011
0d423c  jmpr cc_ULE,0x0d4260
0d423e  movb RL5,0xc284
0d4242  cmpb RL5,0x1f5a
0d4246  jmpr cc_ULE,0x0d4260
0d4248  jb 0xfdf8.0x4,0x0d4260
0d424c  jb 0xfd76.0x8,0x0d4260
0d4250  jnb 0xfd76.0x9,0x0d4260
0d4254  mov r4,0x1ed6
0d4258  mov 0xd2ae,r4
0d425c  bset 0xfd76.0x8
0d425e  jmpr cc_UC,0x0d4286
0d4260  LAB_0d4260: mov r4,0xd2ae
0d4264  cmp r4,#0x0
0d4266  jmpr cc_EQ,0x0d4276
0d4268  jb 0xfdf8.0x4,0x0d4276
0d426c  bset 0xfd76.0x4
0d426e  sub r4,#0x1
0d4270  mov 0xd2ae,r4
0d4274  jmpr cc_UC,0x0d4286
0d4276  LAB_0d4276: bclr 0xfd76.0x4
0d4278  mov 0xd2ae,0xff1c
0d427c  jmpr cc_UC,0x0d4286
0d427e  LAB_0d427e: bclr 0xfd76.0x8
0d4280  bclr 0xfd76.0x4
0d4282  mov 0xd2ae,0xff1c
0d4286  LAB_0d4286: movb RL4,0xe26a
0d428a  cmpb RL4,0x2012
0d428e  jmpr cc_ULE,0x0d42aa
0d4290  movbz r12,RL4
0d4292  movbz r4,0xc285
0d4296  sub r12,r4
0d4298  add r12,#0x40
0d429c  calls 0x098e8e
0d42a0  movbz r5,0x2002
0d42a4  cmp r4,r5
0d42a6  jmpr cc_ULE,0x0d42aa
0d42a8  bset 0xfd76.0x6
0d42aa  LAB_0d42aa: movb RL4,0xe30e
0d42ae  cmpb RL4,0x1f5b
0d42b2  jmpr cc_ULE,0x0d42ce
0d42b4  movbz r12,RL4
0d42b6  movbz r4,0xc284
0d42ba  sub r12,r4
0d42bc  add r12,#0x40
0d42c0  calls 0x098e8e
0d42c4  movbz r5,0x1f3f
0d42c8  cmp r4,r5
0d42ca  jmpr cc_ULE,0x0d42ce
0d42cc  bset 0xfd76.0x7
0d42ce  LAB_0d42ce: movb RL4,0xe30e
0d42d2  cmpb RL4,0x1f56
0d42d6  jmpr cc_NC,0x0d42da
0d42d8  bclr 0xfd76.0x7
0d42da  LAB_0d42da: movb RL4,0xe26a
0d42de  cmpb RL4,0x200f
0d42e2  jmpr cc_NC,0x0d42e6
0d42e4  bclr 0xfd76.0x6
0d42e6  LAB_0d42e6: jnb 0xfd76.0x7,0x0d42f0
0d42ea  jnb 0xfd76.0x6,0x0d42f0
0d42ee  bset 0xfdf8.0x4
0d42f0  LAB_0d42f0: movb RL4,0xe30e
0d42f4  cmpb RL4,0x1f56
0d42f8  jmpr cc_NC,0x0d4306
0d42fa  movb RL5,0xe26a
0d42fe  cmpb RL5,0x200f
0d4302  jmpr cc_NC,0x0d4306
0d4304  bclr 0xfdf8.0x4
0d4306  LAB_0d4306: rets
*/
