// cam_flush_wave_step @ 0bb20a  (240 bytes)

/* 10ms cold-oil solenoid flush square-wave generator (up to 50 cycles, half-period 5 ticks, duties
   -> 0xE19E/0xE19F; S75 twin 0be618) */

void cam_flush_wave_step(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  byte bVar5;
  char cVar6;
  ushort uVar7;
  ushort uVar8;
  
  cVar6 = DAT_00e1a2;
  if (cVar6 == '\0') {
    bVar5 = v_cam_flush_cycle_cnt;
    if ((bVar5 <= c_cam_flush_max_cycles) && (uVar7 = v_cam_flags_b, (uVar7 & 0x100) != 0)) {
      DAT_00e1a2 = 1;
      uVar7 = v_cam_flags_a;
      v_cam_flags_a = uVar7 & 0xfbff;
      DAT_00e1a1 = 1;
    }
  }
  else {
    bVar5 = v_cam_flush_cycle_cnt;
    if ((c_cam_flush_max_cycles < bVar5) || (uVar7 = v_cam_flags_b, (uVar7 & 0x100) == 0)) {
      uVar7 = v_cam_flags_a;
      v_cam_flags_a = uVar7 & 0xfdff;
      DAT_00e1a2 = 0;
    }
  }
  uVar7 = v_cam_flags_a;
  if (((uVar7 & 0x800) == 0) && (uVar7 = v_cam_flags_b, (uVar7 & 0x200) != 0)) {
    v_cam_flush_cycle_cnt = 1;
  }
  uVar8 = v_cam_flags_b;
  uVar7 = v_cam_flags_a;
  v_cam_flags_a = uVar7 & 0xf7ff | ((uVar8 & 0x200) >> 9) << 0xb;
  cVar6 = DAT_00e1a2;
  if (cVar6 != '\0') {
    uVar7 = v_cam_flags_a;
    if ((uVar7 & 0x400) == 0) {
      uVar7 = v_cam_flags_a;
      v_cam_flags_a = uVar7 | 0x400;
      uVar3 = v_cam_tick_10ms;
      DAT_00cb68 = uVar3;
    }
    else {
      sVar4 = v_cam_tick_10ms;
      sVar1 = DAT_00cb68;
      uVar7 = v_cam_flags_a;
      if (((uVar7 & 0x200) == 0) &&
         ((((ushort)DAT_0f1e46 <= (ushort)(sVar4 - sVar1) &&
           (uVar7 = DAT_00fdaa, (uVar7 & 0x1000) != 0)) ||
          (((ushort)DAT_0f1e42 <= (ushort)(sVar4 - sVar1) &&
           (uVar7 = DAT_00fdaa, (uVar7 & 0x1000) == 0)))))) {
        uVar7 = v_cam_flags_a;
        v_cam_flags_a = uVar7 | 0x200;
      }
    }
    uVar7 = v_cam_flags_a;
    if ((uVar7 & 0x200) != 0) {
      bVar5 = DAT_00e1a1;
      if (c_cam_flush_half_per < bVar5) {
        uVar2 = DAT_00cc80;
        v_cam_in_flush_duty = uVar2;
        uVar2 = DAT_00cd97;
        v_cam_ex_flush_duty = uVar2;
      }
      else {
        uVar2 = DAT_00cc81;
        v_cam_in_flush_duty = uVar2;
        uVar2 = DAT_00cd96;
        v_cam_ex_flush_duty = uVar2;
      }
      cVar6 = DAT_00e1a1;
      if (cVar6 != -1) {
        DAT_00e1a1 = cVar6 + '\x01';
      }
      bVar5 = DAT_00e1a1;
      if ((ushort)c_cam_flush_half_per * 2 < (ushort)bVar5) {
        DAT_00e1a1 = 1;
        cVar6 = v_cam_flush_cycle_cnt;
        if (cVar6 != -1) {
          v_cam_flush_cycle_cnt = cVar6 + '\x01';
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0bb20a  movb RL4,0xe1a2
0bb20e  cmpb RL4,#0x0
0bb210  jmpr cc_NE,0x0bb230
0bb212  movb RL5,0xe1a0
0bb216  cmpb RL5,0x18fd
0bb21a  jmpr cc_UGT,0x0bb244
0bb21c  jnb 0xfd42.0x8,0x0bb244
0bb220  movb RL3,#0x1
0bb222  movb 0xe1a2,RL3
0bb226  bclr 0xfd40.0xa
0bb228  movb RL4,#0x1
0bb22a  movb 0xe1a1,RL4
0bb22e  jmpr cc_UC,0x0bb244
0bb230  LAB_0bb230: movb RL4,0xe1a0
0bb234  cmpb RL4,0x18fd
0bb238  jmpr cc_UGT,0x0bb23e
0bb23a  jb 0xfd42.0x8,0x0bb244
0bb23e  LAB_0bb23e: bclr 0xfd40.0x9
0bb240  movb 0xe1a2,0xff1c
0bb244  LAB_0bb244: jb 0xfd40.0xb,0x0bb252
0bb248  jnb 0xfd42.0x9,0x0bb252
0bb24c  movb RL4,#0x1
0bb24e  movb 0xe1a0,RL4
0bb252  LAB_0bb252: bmov 0xfd40.0xb,0xfd42.0x9
0bb256  movb RL4,0xe1a2
0bb25a  cmpb RL4,#0x0
0bb25c  jmpr cc_EQ,0x0bb2f8
0bb25e  jb 0xfd40.0xa,0x0bb26e
0bb262  bset 0xfd40.0xa
0bb264  mov r4,0xcdae
0bb268  mov 0xcb68,r4
0bb26c  jmpr cc_UC,0x0bb294
0bb26e  LAB_0bb26e: mov r12,0xcdae
0bb272  sub r12,0xcb68
0bb276  jb 0xfd40.0x9,0x0bb294
0bb27a  movbz r4,0x1e46
0bb27e  cmp r12,r4
0bb280  jmpr cc_C,0x0bb286
0bb282  jb 0xfdaa.0xc,0x0bb292
0bb286  LAB_0bb286: movbz r4,0x1e42
0bb28a  cmp r12,r4
0bb28c  jmpr cc_C,0x0bb294
0bb28e  jb 0xfdaa.0xc,0x0bb294
0bb292  LAB_0bb292: bset 0xfd40.0x9
0bb294  LAB_0bb294: jnb 0xfd40.0x9,0x0bb2f8
0bb298  movb RL4,0xe1a1
0bb29c  cmpb RL4,0x191d
0bb2a0  jmpr cc_UGT,0x0bb2b4
0bb2a2  movb RL5,0xcc81
0bb2a6  movb 0xe19e,RL5
0bb2aa  movb RL3,0xcd96
0bb2ae  movb 0xe19f,RL3
0bb2b2  jmpr cc_UC,0x0bb2c4
0bb2b4  LAB_0bb2b4: movb RL4,0xcc80
0bb2b8  movb 0xe19e,RL4
0bb2bc  movb RL5,0xcd97
0bb2c0  movb 0xe19f,RL5
0bb2c4  LAB_0bb2c4: movb RL4,0xe1a1
0bb2c8  cmpb RL4,#0xff
0bb2cc  jmpr cc_NC,0x0bb2d4
0bb2ce  addb RL4,#0x1
0bb2d0  movb 0xe1a1,RL4
0bb2d4  LAB_0bb2d4: movbz r4,0xe1a1
0bb2d8  movbz r5,0x191d
0bb2dc  shl r5,#0x1
0bb2de  cmp r4,r5
0bb2e0  jmpr cc_ULE,0x0bb2f8
0bb2e2  movb RL4,#0x1
0bb2e4  movb 0xe1a1,RL4
0bb2e8  movb RL5,0xe1a0
0bb2ec  cmpb RL5,#0xff
0bb2f0  jmpr cc_NC,0x0bb2f8
0bb2f2  addb RL5,#0x1
0bb2f4  movb 0xe1a0,RL5
0bb2f8  LAB_0bb2f8: rets
*/
