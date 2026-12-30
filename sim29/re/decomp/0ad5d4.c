// diag_io_ctrl_10ms @ 0ad5d4  (1240 bytes)

/* 10 ms task 0x30 (sys_task_30_10ms_esp_imm): executes KWP $30/$31 actuator test state machine,
   ramping/clamping override values across 0x92030 entries with safety timeouts */

void diag_io_ctrl_10ms(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  bool bVar5;
  undefined2 uVar6;
  byte bVar7;
  
  DAT_00f3e9 = 0x1a;
  uVar1 = v_eng_wot_io_flags;
  if (((uVar1 & 0x8000) == 0) &&
     ((uVar1 = v_mon_reaction_flags, (uVar1 & 0x40) != 0 ||
      (uVar1 = v_eng_state_flags, (uVar1 & 0x100) != 0)))) {
    uVar1 = v_eng_wot_io_flags;
    if ((uVar1 & 0x4000) != 0) {
      for (bVar7 = 0; bVar7 < DAT_00f3e9; bVar7 = bVar7 + 1) {
        uVar1 = (ushort)bVar7 * 6 - 0xa1e;
        if (*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != 0) {
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 1;
        }
      }
    }
  }
  else {
    for (bVar7 = 0; bVar7 < DAT_00f3e9; bVar7 = bVar7 + 1) {
      *(undefined2 *)((int3)&DAT_00f5e2 + (uint3)((ushort)bVar7 * 6)) = 0;
      *(undefined2 *)((int3)&DAT_00f5e4 + (uint3)((ushort)bVar7 * 6)) = 0;
      uVar1 = *(ushort *)((uint3)((ushort)bVar7 * 0x18) + 0x9203c);
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xff7f;
    }
  }
  bVar5 = false;
  uVar1 = v_mon_reaction_flags;
  if ((((uVar1 & 0x100) != 0) || (uVar1 = v_mon_reaction_flags, (uVar1 & 1) != 0)) ||
     (uVar1 = v_eng_wot_io_flags, (uVar1 & 0x1000) != 0)) {
    for (bVar7 = 0; bVar7 < DAT_00f3e9; bVar7 = bVar7 + 1) {
      uVar3 = (ushort)bVar7 * 0x18;
      uVar1 = uVar3 + 0x603c;
      if ((((*(ushort *)((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
            & 0x40) == 0) || (uVar4 = v_mon_reaction_flags, (uVar4 & 0x40) == 0)) ||
         ((*(byte *)((uint3)uVar3 + 0x92034) & 2) == 0)) {
        if ((((*(ushort *)
                ((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) & 0x20)
              == 0) || (uVar4 = v_mon_reaction_flags, (uVar4 & 0x40) == 0)) ||
           ((*(byte *)((uint3)uVar3 + 0x92034) & 1) == 0)) {
          uVar3 = v_mon_reaction_flags;
          if ((uVar3 & 0x40) != 0) {
            *(undefined2 *)((int3)&DAT_00f5e6 + (uint3)((ushort)bVar7 * 6)) = 0;
            uVar1 = *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
            *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
                 *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xff7f;
            uVar1 = v_eng_wot_io_flags;
            if ((uVar1 & 0x2000) == 0) {
              uVar1 = v_mon_reaction_flags;
              v_mon_reaction_flags = uVar1 & 0xff7f;
            }
          }
        }
        else {
          if ((*(ushort *)
                ((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) & 0x10)
              != 0) {
            uVar6 = DAT_00ca7a;
            *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x92036) & 0x3fff) + 0xf0000) = uVar6
            ;
            uVar3 = *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
            *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
                 *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0xffef;
          }
          uVar1 = *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xff7f | 0x80;
          *(undefined2 *)((int3)&DAT_00f5e6 + (uint3)((ushort)bVar7 * 6)) = 0;
          bVar5 = true;
        }
      }
      else if ((*(ushort *)
                 ((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) & 0x20
               ) == 0) {
        uVar4 = v_mon_reaction_flags;
        v_mon_reaction_flags = uVar4 & 0xffbf;
        bVar5 = true;
        uVar4 = (ushort)bVar7 * 6;
        if (*(short *)((uint3)(uVar4 - 0xa1a & 0x3fff) + 0xf0000) == 0) {
          *(ushort *)((int3)&DAT_00f5e2 + (uint3)uVar4) =
               (ushort)*(byte *)((uint3)(*(ushort *)((uint3)uVar3 + 0x92046) & 0x3fff) + 0xf0000) *
               2 + 1;
          *(ushort *)((int3)&DAT_00f5e4 + (uint3)uVar4) =
               (ushort)*(byte *)((uint3)(*(ushort *)((uint3)uVar3 + 0x92040) & 0x3fff) + 0xf0000) <<
               1;
          *(undefined2 *)((uint3)(uVar4 - 0xa1a & 0x3fff) + 0xf0000) = 1;
          if (*(short *)((uint3)(uVar3 + 0x604a & 0x3fff) + 0xf0000) == 0) {
            *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x92036) & 0x3fff) + 0xf0000) = 0;
          }
          else {
            *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar3 + 0x92036) & 0x3fff) + 0xf0000) =
                 *(undefined2 *)
                  ((uint3)(*(ushort *)((uint3)(uVar3 + 0x604a & 0x3fff) + 0xf0000) & 0x3fff) +
                  0xf0000);
          }
          uVar1 = *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
          *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xff7f | 0x80;
        }
      }
      else {
        bVar5 = true;
      }
    }
    uVar1 = v_eng_wot_io_flags;
    if ((((uVar1 & 0x2000) != 0) && (!bVar5)) && (uVar1 = v_mon_reaction_flags, (uVar1 & 0x80) == 0)
       ) {
      uVar1 = v_mon_reaction_flags;
      v_mon_reaction_flags = uVar1 & 0xffbf;
      uVar1 = v_mon_reaction_flags;
      v_mon_reaction_flags = uVar1 | 0x80;
      for (bVar7 = 0; bVar7 < DAT_00f3e9; bVar7 = bVar7 + 1) {
        uVar1 = (ushort)bVar7 * 0x18;
        if ((*(short *)((uint3)(uVar1 + 0x603e & 0x3fff) + 0xf0000) != 0) &&
           (*(char *)((uint3)(*(ushort *)((uint3)(uVar1 + 0x603e & 0x3fff) + 0xf0000) & 0x3fff) +
                     0xf0000) != '\0')) {
          uVar3 = (ushort)bVar7 * 6;
          if ((*(short *)((uint3)(uVar3 - 0xa1a & 0x3fff) + 0xf0000) == 0) &&
             ((*(byte *)((uint3)uVar1 + 0x92034) & 2) != 0)) {
            *(ushort *)((int3)&DAT_00f5e2 + (uint3)uVar3) =
                 (ushort)*(byte *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92046) & 0x3fff) + 0xf0000)
                 * 2 + 1;
            *(ushort *)((int3)&DAT_00f5e4 + (uint3)uVar3) =
                 (ushort)*(byte *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92040) & 0x3fff) + 0xf0000)
                 << 1;
            if (*(short *)((uint3)(uVar1 + 0x604a & 0x3fff) + 0xf0000) == 0) {
              *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) = 0;
            }
            else {
              *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) =
                   *(undefined2 *)
                    ((uint3)(*(ushort *)((uint3)(uVar1 + 0x604a & 0x3fff) + 0xf0000) & 0x3fff) +
                    0xf0000);
            }
            *(ushort *)((uint3)(*(ushort *)((uint3)uVar1 + 0x9203c) & 0x3fff) + 0xf0000) =
                 *(ushort *)((uint3)(*(ushort *)((uint3)uVar1 + 0x9203c) & 0x3fff) + 0xf0000) &
                 0xff7f | 0x80;
            *(undefined2 *)((uint3)(uVar3 - 0xa1a & 0x3fff) + 0xf0000) = 1;
          }
        }
      }
    }
  }
  if (((bVar5) || (uVar1 = v_mon_reaction_flags, (uVar1 & 0x40) == 0)) ||
     (uVar1 = v_mon_reaction_flags, (uVar1 & 0x80) != 0)) {
    uVar1 = v_mon_reaction_flags;
    v_mon_reaction_flags = uVar1 | 0x100;
  }
  else {
    uVar1 = v_mon_reaction_flags;
    v_mon_reaction_flags = uVar1 & 0xfeff;
  }
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 & 0xfffe;
  uVar1 = v_eng_wot_io_flags;
  v_eng_wot_io_flags = uVar1 & 0xefff;
  for (bVar7 = 0; bVar7 < DAT_00f3e9; bVar7 = bVar7 + 1) {
    uVar1 = (ushort)bVar7 * 0x18;
    cVar2 = *(char *)((uint3)uVar1 + 0x92034);
    if ((cVar2 == '\x04') || (cVar2 == '\b')) {
      uVar3 = uVar1 + 0x603c;
      if (((*(ushort *)((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
           & 8) == 0) &&
         ((*(ushort *)((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) &
          0x80) != 0)) {
        *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92038) & 0x3fff) + 0xf0000);
        uVar1 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 0xff7f;
      }
      else if ((*(ushort *)
                 ((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) & 8)
               != 0) {
        uVar4 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)(uVar4 & 0x3fff) + 0xf0000) & 0xff7f | 0x80;
        if ((*(ushort *)((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
            & 4) == 0) {
          if ((*(ushort *)
                ((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) & 2) ==
              0) {
            if ((*(ushort *)
                  ((uint3)(*(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) & 1)
                != 0) {
              uVar3 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
              *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
                   *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) & 0xff7f;
              *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92038) & 0x3fff) + 0xf0000) =
                   *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000);
              obd_inh_stub_esp(6,bVar7,3);
            }
          }
          else {
            if (cVar2 == '\x04') {
              uVar6 = lib_add_sat_u16(*(undefined2 *)
                                       ((uint3)(*(ushort *)
                                                 ((uint3)(uVar1 + 0x6036 & 0x3fff) + 0xf0000) &
                                               0x3fff) + 0xf0000),
                                      *(undefined2 *)
                                       ((uint3)(*(ushort *)((uint3)uVar1 + 0x9203a) & 0x3fff) +
                                       0xf0000));
              *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) =
                   uVar6;
            }
            else if (cVar2 == '\b') {
              uVar6 = lib_add_sat_s16(*(undefined2 *)
                                       ((uint3)(*(ushort *)
                                                 ((uint3)(uVar1 + 0x6036 & 0x3fff) + 0xf0000) &
                                               0x3fff) + 0xf0000),
                                      *(undefined2 *)
                                       ((uint3)(*(ushort *)((uint3)uVar1 + 0x9203a) & 0x3fff) +
                                       0xf0000));
              *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) =
                   uVar6;
            }
            obd_inh_stub_esp(6,bVar7,0);
          }
        }
        else {
          if (cVar2 == '\x04') {
            uVar6 = lib_sub_sat_u16(*(undefined2 *)
                                     ((uint3)(*(ushort *)
                                               ((uint3)(uVar1 + 0x6036 & 0x3fff) + 0xf0000) & 0x3fff
                                             ) + 0xf0000),
                                    *(undefined2 *)
                                     ((uint3)(*(ushort *)((uint3)uVar1 + 0x9203a) & 0x3fff) +
                                     0xf0000));
            *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) = uVar6
            ;
          }
          else if (cVar2 == '\b') {
            uVar6 = lib_sub_sat_s16(*(undefined2 *)
                                     ((uint3)(*(ushort *)
                                               ((uint3)(uVar1 + 0x6036 & 0x3fff) + 0xf0000) & 0x3fff
                                             ) + 0xf0000),
                                    *(undefined2 *)
                                     ((uint3)(*(ushort *)((uint3)uVar1 + 0x9203a) & 0x3fff) +
                                     0xf0000));
            *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) = uVar6
            ;
          }
          obd_inh_stub_esp(6,bVar7,0);
        }
      }
    }
  }
  bVar5 = true;
  for (bVar7 = 0; bVar7 < DAT_00f3e9; bVar7 = bVar7 + 1) {
    uVar1 = (ushort)bVar7 * 6 - 0xa1e;
    if (*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) != 0) {
      uVar3 = (short)&ax_mon_load_model_tps + (ushort)bVar7 * 6;
      if (*(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) == 0) {
        *(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + -1;
        if (*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) == 0) {
          uVar1 = (ushort)bVar7 * 0x18;
          *(ushort *)((uint3)(*(ushort *)((uint3)uVar1 + 0x9203c) & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(*(ushort *)((uint3)uVar1 + 0x9203c) & 0x3fff) + 0xf0000) & 0xff7f
          ;
          if (*(short *)((uint3)(uVar1 + 0x604a & 0x3fff) + 0xf0000) == 0) {
            *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) = 0;
          }
          else {
            *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) =
                 *(undefined2 *)
                  ((uint3)(*(ushort *)((uint3)(uVar1 + 0x604a & 0x3fff) + 0xf0000) & 0x3fff) +
                  0xf0000);
          }
        }
        else {
          if (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0xf0000) % 2 == 0) {
            uVar1 = (ushort)bVar7 * 0x18;
            *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
                 (ushort)*(byte *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92042) & 0x3fff) + 0xf0000)
                 * 2 + -1;
            if (*(short *)((uint3)(uVar1 + 0x6048 & 0x3fff) + 0xf0000) == 0) {
              *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) = 1;
            }
            else {
              *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) =
                   *(undefined2 *)
                    ((uint3)(*(ushort *)((uint3)(uVar1 + 0x6048 & 0x3fff) + 0xf0000) & 0x3fff) +
                    0xf0000);
            }
          }
          else {
            uVar1 = (ushort)bVar7 * 0x18;
            if (*(char *)((uint3)(*(ushort *)((uint3)(uVar1 + 0x6044 & 0x3fff) + 0xf0000) & 0x3fff)
                         + 0xf0000) != '\0') {
              *(ushort *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
                   (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(uVar1 + 0x6044 & 0x3fff) + 0xf0000)
                                            & 0x3fff) + 0xf0000) * 2 + -1;
              if (*(short *)((uint3)(uVar1 + 0x604a & 0x3fff) + 0xf0000) == 0) {
                *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) = 0
                ;
              }
              else {
                *(undefined2 *)((uint3)(*(ushort *)((uint3)uVar1 + 0x92036) & 0x3fff) + 0xf0000) =
                     *(undefined2 *)
                      ((uint3)(*(ushort *)((uint3)(uVar1 + 0x604a & 0x3fff) + 0xf0000) & 0x3fff) +
                      0xf0000);
              }
            }
          }
          bVar5 = false;
        }
      }
      else {
        *(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + -1;
        bVar5 = false;
      }
    }
  }
  if (bVar5) {
    uVar1 = v_mon_reaction_flags;
    v_mon_reaction_flags = uVar1 | 0x40;
  }
  return;
}


/* ---- disassembly ----
0ad5d4  mov [-r0],r9
0ad5d6  mov [-r0],r8
0ad5d8  mov [-r0],r7
0ad5da  mov [-r0],r6
0ad5dc  sub r0,#0x2
0ad5de  movb RL4,#0x1a
0ad5e2  movb 0xf3e9,RL4
0ad5e6  jb 0xfd32.0xf,0x0ad5f2
0ad5ea  jb 0xfd34.0x6,0x0ad62a
0ad5ee  jb 0xfd30.0x8,0x0ad62a
0ad5f2  LAB_0ad5f2: movb RL6,#0x0
0ad5f4  jmpr cc_UC,0x0ad622
0ad5f6  LAB_0ad5f6: mov r4,#0x0
0ad5f8  movbz r5,RL6
0ad5fa  mov r8,r5
0ad5fc  shl r8,#0x2
0ad5fe  sub r8,r5
0ad600  shl r8,#0x1
0ad602  mov [r8+#0xf5e2],r4
0ad606  mov [r8+#0xf5e4],r4
0ad60a  movbz r4,RL6
0ad60c  mov r5,r4
0ad60e  shl r5,#0x2
0ad610  sub r5,r4
0ad612  shl r5,#0x3
0ad614  mov r4,[r5+#0x603c]
0ad618  mov r5,[r4]
0ad61a  and r5,#0xff7f
0ad61e  mov [r4],r5
0ad620  addb RL6,#0x1
0ad622  LAB_0ad622: cmpb RL6,0xf3e9
0ad626  jmpr cc_C,0x0ad5f6
0ad628  jmpr cc_UC,0x0ad654
0ad62a  LAB_0ad62a: jnb 0xfd32.0xe,0x0ad654
0ad62e  movb RL6,#0x0
0ad630  jmpr cc_UC,0x0ad64e
0ad632  LAB_0ad632: mov r8,#0xf5e2
0ad636  movbz r4,RL6
0ad638  mov r5,r4
0ad63a  shl r5,#0x2
0ad63c  sub r5,r4
0ad63e  shl r5,#0x1
0ad640  add r8,r5
0ad642  mov r4,[r8]
0ad644  cmp r4,#0x0
0ad646  jmpr cc_EQ,0x0ad64c
0ad648  mov r4,#0x1
0ad64a  mov [r8],r4
0ad64c  LAB_0ad64c: addb RL6,#0x1
0ad64e  LAB_0ad64e: cmpb RL6,0xf3e9
0ad652  jmpr cc_C,0x0ad632
0ad654  LAB_0ad654: bclr r9.0x0
0ad656  jb 0xfd34.0x8,0x0ad666
0ad65a  jb 0xfd34.0x0,0x0ad666
0ad65e  jb 0xfd32.0xc,0x0ad666
0ad662  jmpa cc_UC,0x0ad82a
0ad666  LAB_0ad666: movb RL6,#0x0
0ad668  jmpa cc_UC,0x0ad77a
0ad66c  LAB_0ad66c: mov r8,#0x603c
0ad670  movbz r4,RL6
0ad672  mov r1,r4
0ad674  shl r1,#0x2
0ad676  sub r1,r4
0ad678  shl r1,#0x3
0ad67a  add r8,r1
0ad67c  mov r4,[r8]
0ad67e  mov r5,[r4]
0ad680  jnb r5.0x6,0x0ad706
0ad684  jnb 0xfd34.0x6,0x0ad706
0ad688  movb RL4,[r1+#0x6034]
0ad68c  andb RL4,#0x2
0ad68e  cmpb RL4,#0x0
0ad690  jmpr cc_EQ,0x0ad706
0ad692  mov r4,[r8]
0ad694  mov r5,[r4]
0ad696  jnb r5.0x5,0x0ad6a0
0ad69a  bset r9.0x0
0ad69c  jmpa cc_UC,0x0ad778
0ad6a0  LAB_0ad6a0: bclr 0xfd34.0x6
0ad6a2  bset r9.0x0
0ad6a4  mov r2,#0xf5e6
0ad6a8  movbz r4,RL6
0ad6aa  mov r3,r4
0ad6ac  shl r3,#0x2
0ad6ae  sub r3,r4
0ad6b0  shl r3,#0x1
0ad6b2  add r2,r3
0ad6b4  mov r4,[r2]
0ad6b6  cmp r4,#0x0
0ad6b8  jmpr cc_NE,0x0ad778
0ad6ba  mov r4,[r1+#0x6046]
0ad6be  movb RL5,[r4]
0ad6c0  movbz r4,RL5
0ad6c2  shl r4,#0x1
0ad6c4  add r4,#0x1
0ad6c6  mov [r3+#0xf5e2],r4
0ad6ca  mov r4,[r1+#0x6040]
0ad6ce  movb RL5,[r4]
0ad6d0  movbz r4,RL5
0ad6d2  shl r4,#0x1
0ad6d4  mov [r3+#0xf5e4],r4
0ad6d8  mov r4,#0x1
0ad6da  mov [r2],r4
0ad6dc  mov r2,#0x604a
0ad6e0  add r2,r1
0ad6e2  mov r4,[r2]
0ad6e4  cmp r4,#0x0
0ad6e6  jmpr cc_NE,0x0ad6f2
0ad6e8  mov r4,#0x0
0ad6ea  mov r5,[r1+#0x6036]
0ad6ee  mov [r5],r4
0ad6f0  jmpr cc_UC,0x0ad6fa
0ad6f2  LAB_0ad6f2: mov r4,[r2]
0ad6f4  mov r5,[r1+#0x6036]
0ad6f8  mov [r5],[r4]
0ad6fa  LAB_0ad6fa: mov r4,[r8]
0ad6fc  mov r5,[r4]
0ad6fe  bfldl r5,#0x80,#0x80
0ad702  mov [r4],r5
0ad704  jmpr cc_UC,0x0ad778
0ad706  LAB_0ad706: mov r4,[r8]
0ad708  mov r5,[r4]
0ad70a  jnb r5.0x5,0x0ad754
0ad70e  jnb 0xfd34.0x6,0x0ad754
0ad712  movb RL4,[r1+#0x6034]
0ad716  andb RL4,#0x1
0ad718  cmpb RL4,#0x0
0ad71a  jmpr cc_EQ,0x0ad754
0ad71c  mov r4,[r8]
0ad71e  mov r5,[r4]
0ad720  jnb r5.0x4,0x0ad736
0ad724  mov r4,[r1+#0x6036]
0ad728  mov [r4],0xca7a
0ad72c  mov r4,[r8]
0ad72e  mov r5,[r4]
0ad730  and r5,#0xffef
0ad734  mov [r4],r5
0ad736  LAB_0ad736: mov r4,[r8]
0ad738  mov r5,[r4]
0ad73a  bfldl r5,#0x80,#0x80
0ad73e  mov [r4],r5
0ad740  mov r4,#0x0
0ad742  movbz r5,RL6
0ad744  mov r2,r5
0ad746  shl r2,#0x2
0ad748  sub r2,r5
0ad74a  shl r2,#0x1
0ad74c  mov [r2+#0xf5e6],r4
0ad750  bset r9.0x0
0ad752  jmpr cc_UC,0x0ad778
0ad754  LAB_0ad754: jnb 0xfd34.0x6,0x0ad778
0ad758  mov r4,#0x0
0ad75a  movbz r5,RL6
0ad75c  mov r2,r5
0ad75e  shl r2,#0x2
0ad760  sub r2,r5
0ad762  shl r2,#0x1
0ad764  mov [r2+#0xf5e6],r4
0ad768  mov r4,[r8]
0ad76a  mov r5,[r4]
0ad76c  and r5,#0xff7f
0ad770  mov [r4],r5
0ad772  jb 0xfd32.0xd,0x0ad778
0ad776  bclr 0xfd34.0x7
0ad778  LAB_0ad778: addb RL6,#0x1
0ad77a  LAB_0ad77a: cmpb RL6,0xf3e9
0ad77e  jmpa cc_C,0x0ad66c
0ad782  jnb 0xfd32.0xd,0x0ad82a
0ad786  jb r9.0x0,0x0ad82a
0ad78a  jb 0xfd34.0x7,0x0ad82a
0ad78e  bclr 0xfd34.0x6
0ad790  bset 0xfd34.0x7
0ad792  movb RL6,#0x0
0ad794  jmpr cc_UC,0x0ad824
0ad796  LAB_0ad796: mov r8,#0x603e
0ad79a  movbz r4,RL6
0ad79c  mov r1,r4
0ad79e  shl r1,#0x2
0ad7a0  sub r1,r4
0ad7a2  shl r1,#0x3
0ad7a4  add r8,r1
0ad7a6  mov r4,[r8]
0ad7a8  cmp r4,#0x0
0ad7aa  jmpr cc_EQ,0x0ad822
0ad7ac  mov r4,[r8]
0ad7ae  movb RL5,[r4]
0ad7b0  cmpb RL5,#0x0
0ad7b2  jmpr cc_EQ,0x0ad822
0ad7b4  mov r8,#0xf5e6
0ad7b8  movbz r4,RL6
0ad7ba  mov r2,r4
0ad7bc  shl r2,#0x2
0ad7be  sub r2,r4
0ad7c0  shl r2,#0x1
0ad7c2  add r8,r2
0ad7c4  mov r4,[r8]
0ad7c6  cmp r4,#0x0
0ad7c8  jmpr cc_NE,0x0ad822
0ad7ca  movb RL4,[r1+#0x6034]
0ad7ce  movbz r4,RL4
0ad7d0  and r4,#0x2
0ad7d2  cmp r4,#0x0
0ad7d4  jmpr cc_EQ,0x0ad822
0ad7d6  mov r4,[r1+#0x6046]
0ad7da  movb RL5,[r4]
0ad7dc  movbz r4,RL5
0ad7de  shl r4,#0x1
0ad7e0  add r4,#0x1
0ad7e2  mov [r2+#0xf5e2],r4
0ad7e6  mov r4,[r1+#0x6040]
0ad7ea  movb RL5,[r4]
0ad7ec  movbz r4,RL5
0ad7ee  shl r4,#0x1
0ad7f0  mov [r2+#0xf5e4],r4
0ad7f4  mov r2,#0x604a
0ad7f8  add r2,r1
0ad7fa  mov r4,[r2]
0ad7fc  cmp r4,#0x0
0ad7fe  jmpr cc_NE,0x0ad80a
0ad800  mov r4,#0x0
0ad802  mov r5,[r1+#0x6036]
0ad806  mov [r5],r4
0ad808  jmpr cc_UC,0x0ad812
0ad80a  LAB_0ad80a: mov r4,[r2]
0ad80c  mov r5,[r1+#0x6036]
0ad810  mov [r5],[r4]
0ad812  LAB_0ad812: mov r4,[r1+#0x603c]
0ad816  mov r5,[r4]
0ad818  bfldl r5,#0x80,#0x80
0ad81c  mov [r4],r5
0ad81e  mov r4,#0x1
0ad820  mov [r8],r4
0ad822  LAB_0ad822: addb RL6,#0x1
0ad824  LAB_0ad824: cmpb RL6,0xf3e9
0ad828  jmpr cc_C,0x0ad796
0ad82a  LAB_0ad82a: jb r9.0x0,0x0ad836
0ad82e  jnb 0xfd34.0x6,0x0ad836
0ad832  jnb 0xfd34.0x7,0x0ad83a
0ad836  LAB_0ad836: bset 0xfd34.0x8
0ad838  jmpr cc_UC,0x0ad83c
0ad83a  LAB_0ad83a: bclr 0xfd34.0x8
0ad83c  LAB_0ad83c: bclr 0xfd34.0x0
0ad83e  bclr 0xfd32.0xc
0ad840  movb RL6,#0x0
0ad842  jmpa cc_UC,0x0ad982
0ad846  LAB_0ad846: movbz r4,RL6
0ad848  mov r8,r4
0ad84a  shl r8,#0x2
0ad84c  sub r8,r4
0ad84e  shl r8,#0x3
0ad850  movb RL7,[r8+#0x6034]
0ad854  cmpb RL7,#0x4
0ad856  jmpr cc_EQ,0x0ad860
0ad858  cmpb RL7,#0x8
0ad85c  jmpa cc_NE,0x0ad980
0ad860  LAB_0ad860: mov r4,#0x603c
0ad864  add r4,r8
0ad866  mov [r0],r4
0ad868  mov r5,[r4]
0ad86a  mov r2,[r5]
0ad86c  jb r2.0x3,0x0ad87c
0ad870  mov r5,[r4]
0ad872  mov r2,[r5]
0ad874  jnb r2.0x7,0x0ad87c
0ad878  jmpa cc_UC,0x0ad96a
0ad87c  LAB_0ad87c: mov r4,[r0]
0ad87e  mov r5,[r4]
0ad880  mov r2,[r5]
0ad882  jb r2.0x3,0x0ad88a
0ad886  jmpa cc_UC,0x0ad980
0ad88a  LAB_0ad88a: mov r5,[r4]
0ad88c  mov r2,[r5]
0ad88e  bfldl r2,#0x80,#0x80
0ad892  mov [r5],r2
0ad894  mov r4,[r0]
0ad896  mov r5,[r4]
0ad898  mov r2,[r5]
0ad89a  jnb r2.0x2,0x0ad8ea
0ad89e  cmpb RL7,#0x4
0ad8a0  jmpr cc_NE,0x0ad8be
0ad8a2  mov r5,#0x6036
0ad8a6  add r5,r8
0ad8a8  mov r2,[r5]
0ad8aa  mov r12,[r2]
0ad8ac  mov r5,[r8+#0x603a]
0ad8b0  mov r13,[r5]
0ad8b2  calls 0x09909e
0ad8b6  mov r5,[r8+#0x6036]
0ad8ba  mov [r5],r4
0ad8bc  jmpr cc_UC,0x0ad8de
0ad8be  LAB_0ad8be: cmpb RL7,#0x8
0ad8c2  jmpr cc_NE,0x0ad8de
0ad8c4  mov r4,#0x6036
0ad8c8  add r4,r8
0ad8ca  mov r5,[r4]
0ad8cc  mov r12,[r5]
0ad8ce  mov r4,[r8+#0x603a]
0ad8d2  mov r13,[r4]
0ad8d4  calls 0x09904a
0ad8d8  mov r5,[r8+#0x6036]
0ad8dc  mov [r5],r4
0ad8de  LAB_0ad8de: mov r12,#0x6
0ad8e0  movbz r13,RL6
0ad8e2  mov r14,#0x0
0ad8e4  calls 0x09fffc
0ad8e8  jmpr cc_UC,0x0ad980
0ad8ea  LAB_0ad8ea: mov r4,[r0]
0ad8ec  mov r5,[r4]
0ad8ee  mov r2,[r5]
0ad8f0  jnb r2.0x1,0x0ad940
0ad8f4  cmpb RL7,#0x4
0ad8f6  jmpr cc_NE,0x0ad914
0ad8f8  mov r5,#0x6036
0ad8fc  add r5,r8
0ad8fe  mov r2,[r5]
0ad900  mov r12,[r2]
0ad902  mov r5,[r8+#0x603a]
0ad906  mov r13,[r5]
0ad908  calls 0x09854e
0ad90c  mov r5,[r8+#0x6036]
0ad910  mov [r5],r4
0ad912  jmpr cc_UC,0x0ad934
0ad914  LAB_0ad914: cmpb RL7,#0x8
0ad918  jmpr cc_NE,0x0ad934
0ad91a  mov r4,#0x6036
0ad91e  add r4,r8
0ad920  mov r5,[r4]
0ad922  mov r12,[r5]
0ad924  mov r4,[r8+#0x603a]
0ad928  mov r13,[r4]
0ad92a  calls 0x0984b2
0ad92e  mov r5,[r8+#0x6036]
0ad932  mov [r5],r4
0ad934  LAB_0ad934: mov r12,#0x6
0ad936  movbz r13,RL6
0ad938  mov r14,#0x0
0ad93a  calls 0x09fffc
0ad93e  jmpr cc_UC,0x0ad980
0ad940  LAB_0ad940: mov r4,[r0]
0ad942  mov r5,[r4]
0ad944  mov r2,[r5]
0ad946  jnb r2.0x0,0x0ad980
0ad94a  mov r5,[r4]
0ad94c  mov r2,[r5]
0ad94e  and r2,#0xff7f
0ad952  mov [r5],r2
0ad954  mov r4,[r8+#0x6036]
0ad958  mov r5,[r8+#0x6038]
0ad95c  mov [r5],[r4]
0ad95e  mov r12,#0x6
0ad960  movbz r13,RL6
0ad962  mov r14,#0x3
0ad964  calls 0x09fffc
0ad968  jmpr cc_UC,0x0ad980
0ad96a  LAB_0ad96a: mov r4,[r8+#0x6038]
0ad96e  mov r5,[r8+#0x6036]
0ad972  mov [r5],[r4]
0ad974  mov r4,[r0]
0ad976  mov r5,[r4]
0ad978  mov r2,[r5]
0ad97a  and r2,#0xff7f
0ad97e  mov [r5],r2
0ad980  LAB_0ad980: addb RL6,#0x1
0ad982  LAB_0ad982: cmpb RL6,0xf3e9
0ad986  jmpa cc_C,0x0ad846
0ad98a  bset r9.0x1
0ad98c  movb RL6,#0x0
0ad98e  jmpa cc_UC,0x0ada92
0ad992  LAB_0ad992: mov r8,#0xf5e2
0ad996  movbz r4,RL6
0ad998  mov r1,r4
0ad99a  shl r1,#0x2
0ad99c  sub r1,r4
0ad99e  shl r1,#0x1
0ad9a0  add r8,r1
0ad9a2  mov r4,[r8]
0ad9a4  cmp r4,#0x0
0ad9a6  jmpa cc_EQ,0x0ada90
0ad9aa  mov r2,#0xf5e4
0ad9ae  add r2,r1
0ad9b0  mov r4,[r2]
0ad9b2  cmp r4,#0x0
0ad9b4  jmpr cc_NE,0x0ada88
0ad9b6  mov r4,[r8]
0ad9b8  sub r4,#0x1
0ad9ba  mov [r8],r4
0ad9bc  mov r4,[r8]
0ad9be  cmp r4,#0x0
0ad9c0  jmpr cc_NE,0x0ad9f8
0ad9c2  movbz r4,RL6
0ad9c4  mov r1,r4
0ad9c6  shl r1,#0x2
0ad9c8  sub r1,r4
0ad9ca  shl r1,#0x3
0ad9cc  mov r4,[r1+#0x603c]
0ad9d0  mov r5,[r4]
0ad9d2  and r5,#0xff7f
0ad9d6  mov [r4],r5
0ad9d8  mov r3,#0x604a
0ad9dc  add r3,r1
0ad9de  mov r4,[r3]
0ad9e0  cmp r4,#0x0
0ad9e2  jmpr cc_NE,0x0ad9ee
0ad9e4  mov r4,#0x0
0ad9e6  mov r5,[r1+#0x6036]
0ad9ea  mov [r5],r4
0ad9ec  jmpr cc_UC,0x0ada90
0ad9ee  LAB_0ad9ee: mov r4,[r3]
0ad9f0  mov r5,[r1+#0x6036]
0ad9f4  mov [r5],[r4]
0ad9f6  jmpr cc_UC,0x0ada90
0ad9f8  LAB_0ad9f8: mov r4,[r8]
0ad9fa  mov r5,#0x2
0ad9fc  mov 0xfe0e,r4
0ada00  divu r5
0ada02  mov r4,0xfe0c
0ada06  cmp r4,#0x0
0ada08  jmpr cc_NE,0x0ada42
0ada0a  movbz r3,RL6
0ada0c  mov r8,r3
0ada0e  shl r8,#0x2
0ada10  sub r8,r3
0ada12  shl r8,#0x3
0ada14  mov r3,[r8+#0x6042]
0ada18  movb RL4,[r3]
0ada1a  movbz r4,RL4
0ada1c  shl r4,#0x1
0ada1e  sub r4,#0x1
0ada20  mov [r2],r4
0ada22  mov r1,#0x6048
0ada26  add r1,r8
0ada28  mov r4,[r1]
0ada2a  cmp r4,#0x0
0ada2c  jmpr cc_NE,0x0ada38
0ada2e  mov r4,#0x1
0ada30  mov r5,[r8+#0x6036]
0ada34  mov [r5],r4
0ada36  jmpr cc_UC,0x0ada84
0ada38  LAB_0ada38: mov r4,[r1]
0ada3a  mov r5,[r8+#0x6036]
0ada3e  mov [r5],[r4]
0ada40  jmpr cc_UC,0x0ada84
0ada42  LAB_0ada42: mov r8,#0x6044
0ada46  movbz r4,RL6
0ada48  mov r1,r4
0ada4a  shl r1,#0x2
0ada4c  sub r1,r4
0ada4e  shl r1,#0x3
0ada50  add r8,r1
0ada52  mov r4,[r8]
0ada54  movb RL5,[r4]
0ada56  cmpb RL5,#0x0
0ada58  jmpr cc_EQ,0x0ada84
0ada5a  mov r4,[r8]
0ada5c  movb RL5,[r4]
0ada5e  movbz r4,RL5
0ada60  shl r4,#0x1
0ada62  sub r4,#0x1
0ada64  mov [r2],r4
0ada66  mov r8,#0x604a
0ada6a  add r8,r1
0ada6c  mov r4,[r8]
0ada6e  cmp r4,#0x0
0ada70  jmpr cc_NE,0x0ada7c
0ada72  mov r4,#0x0
0ada74  mov r5,[r1+#0x6036]
0ada78  mov [r5],r4
0ada7a  jmpr cc_UC,0x0ada84
0ada7c  LAB_0ada7c: mov r4,[r8]
0ada7e  mov r5,[r1+#0x6036]
0ada82  mov [r5],[r4]
0ada84  LAB_0ada84: bclr r9.0x1
0ada86  jmpr cc_UC,0x0ada90
0ada88  LAB_0ada88: mov r4,[r2]
0ada8a  sub r4,#0x1
0ada8c  mov [r2],r4
0ada8e  bclr r9.0x1
0ada90  LAB_0ada90: addb RL6,#0x1
0ada92  LAB_0ada92: cmpb RL6,0xf3e9
0ada96  jmpa cc_C,0x0ad992
0ada9a  jnb r9.0x1,0x0adaa0
0ada9e  bset 0xfd34.0x6
0adaa0  LAB_0adaa0: add r0,#0x2
0adaa2  mov r6,[r0+]
0adaa4  mov r7,[r0+]
0adaa6  mov r8,[r0+]
0adaa8  mov r9,[r0+]
0adaaa  rets
*/
