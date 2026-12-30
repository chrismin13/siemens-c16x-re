// thr_setpoint_select_10ms @ 0cccea  (478 bytes)

/* Task 0x10 (10 ms air): outputs final throttle setpoint 0xD194 = 0xD0AA<<2 normally, or test modes
   (0xF22BB/BC/BD) or KWP devctl override 0xCAB2 clamped [0xF1FF0, 0xF1FEE] */

void thr_setpoint_select_10ms(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  if ((DAT_0f22bd == '\0') || (DAT_0f22bc != '\0')) {
    DAT_00d196 = 0;
    if ((DAT_0f22bc == '\0') || (DAT_0f22bd != '\0')) {
      if (DAT_0f22bb == '\0') {
        sVar1 = v_thr_ang_sp;
        v_thr_sp_final = sVar1 << 2;
      }
      else {
        uVar6 = v_eng_state_flags;
        if ((uVar6 & 0x200) == 0) {
          uVar6 = v_mon_state_flags;
          if ((uVar6 & 0x40) == 0) {
            sVar1 = v_thr_ang_sp;
            v_thr_sp_final = sVar1 << 2;
          }
          else {
            uVar2 = v_rpm_u8;
            lib_axis_set_a_u8(0x659,0x3d,uVar2);
            uVar2 = v_ect;
            lib_axis_set_b_u8(0xafc,0x3d,uVar2);
            uVar6 = lib_split2d_u16((short)&DAT_0f1cca,0x3f);
            uVar5 = v_thr_sp_final;
            sVar1 = v_thr_ang_sp;
            uVar4 = lib_absdiff_u16(uVar5,sVar1 << 2);
            if (uVar6 < uVar4) {
              sVar1 = v_thr_ang_sp;
              uVar4 = v_thr_sp_final;
              if ((ushort)(sVar1 * 4) < uVar4) {
                uVar5 = v_thr_sp_final;
                uVar5 = lib_sub_sat_u16(uVar5,uVar6);
                v_thr_sp_final = uVar5;
              }
              else {
                uVar5 = v_thr_sp_final;
                uVar5 = lib_add_sat_u16(uVar5,uVar6);
                v_thr_sp_final = uVar5;
              }
            }
            else {
              sVar1 = v_thr_ang_sp;
              v_thr_sp_final = sVar1 << 2;
              uVar6 = v_mon_state_flags;
              v_mon_state_flags = uVar6 & 0xffbf;
            }
          }
        }
        else {
          uVar6 = v_mon_state_flags;
          v_mon_state_flags = uVar6 | 0x40;
          v_thr_sp_final = 0x2244;
        }
      }
    }
    else {
      uVar2 = v_ect;
      lib_axis_set_a_u8(0xb05,0x3d,uVar2);
      uVar5 = lib_split1d_u16((short)&DAT_0f1d5e,0x3f);
      uVar2 = v_pedal_u8;
      lib_axis_set_a_u8(0x8ce,0x3d,uVar2);
      uVar3 = lib_split1d_u16((short)&c_ped_brk_ovr_ramp_up,0x3f);
      uVar5 = lib_add_sat_u16(uVar5,uVar3);
      v_thr_sp_final = uVar5;
    }
  }
  else {
    uVar5 = DAT_00d196;
    lib_axis_set_a_u16(0x9ae,0x3d,uVar5);
    uVar5 = lib_split1d_u16((short)&DAT_0f1d4a,0x3f);
    v_thr_sp_final = uVar5;
    uVar6 = DAT_00d196;
    if (DAT_0f1eaa < uVar6) {
      DAT_00d196 = 0;
    }
    else {
      sVar1 = DAT_00d196;
      if (sVar1 != -1) {
        DAT_00d196 = sVar1 + 1;
      }
    }
  }
  uVar6 = DAT_00ca80;
  if (((uVar6 & 0x80) != 0) && (uVar6 = v_eng_state_flags, (uVar6 & 0x100) != 0)) {
    if (DAT_0f22b8 == '\0') {
      uVar6 = DAT_00cab2;
      if (c_thr_devctl_max < uVar6) {
        v_thr_sp_final = c_thr_devctl_max;
      }
      else {
        uVar6 = DAT_00cab2;
        if (uVar6 < c_thr_devctl_min) {
          v_thr_sp_final = c_thr_devctl_min;
        }
        else {
          uVar5 = DAT_00cab2;
          v_thr_sp_final = uVar5;
        }
      }
    }
    else {
      uVar5 = DAT_00cab2;
      uVar6 = lib_mul_u16_u8_shr8(DAT_0f18b8,uVar5);
      if (c_thr_devctl_max < uVar6) {
        v_thr_sp_final = c_thr_devctl_max;
      }
      else if (uVar6 < c_thr_devctl_min) {
        v_thr_sp_final = c_thr_devctl_min;
      }
      else {
        v_thr_sp_final = uVar6;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0cccea  mov [-r0],r9
0cccec  movb RL4,0x22bd
0cccf0  cmpb RL4,#0x0
0cccf2  jmpr cc_EQ,0x0ccd44
0cccf4  movb RL5,0x22bc
0cccf8  cmpb RL5,#0x0
0cccfa  jmpr cc_NE,0x0ccd44
0cccfc  mov r12,#0x9ae
0ccd00  mov r13,#0x3d
0ccd04  mov r14,0xd196
0ccd08  calls 0x09749e
0ccd0c  mov r12,#0x1d4a
0ccd10  mov r13,#0x3f
0ccd14  calls 0x0975b4
0ccd18  mov 0xd194,r4
0ccd1c  mov r5,0xd196
0ccd20  cmp r5,0x1eaa
0ccd24  jmpr cc_ULE,0x0ccd2e
0ccd26  mov 0xd196,0xff1c
0ccd2a  jmpa cc_UC,0x0cce4c
0ccd2e  LAB_0ccd2e: mov r4,0xd196
0ccd32  cmp r4,#0xffff
0ccd36  jmpa cc_NC,0x0cce4c
0ccd3a  add r4,#0x1
0ccd3c  mov 0xd196,r4
0ccd40  jmpa cc_UC,0x0cce4c
0ccd44  LAB_0ccd44: mov 0xd196,0xff1c
0ccd48  movb RL4,0x22bc
0ccd4c  cmpb RL4,#0x0
0ccd4e  jmpr cc_EQ,0x0ccda0
0ccd50  movb RL5,0x22bd
0ccd54  cmpb RL5,#0x0
0ccd56  jmpr cc_NE,0x0ccda0
0ccd58  mov r12,#0xb05
0ccd5c  mov r13,#0x3d
0ccd60  movbz r14,0xe30e
0ccd64  calls 0x0973ea
0ccd68  mov r12,#0x1d5e
0ccd6c  mov r13,#0x3f
0ccd70  calls 0x0975b4
0ccd74  mov r9,r4
0ccd76  mov r12,#0x8ce
0ccd7a  mov r13,#0x3d
0ccd7e  movbz r14,0xe2d7
0ccd82  calls 0x0973ea
0ccd86  mov r12,#0x1d72
0ccd8a  mov r13,#0x3f
0ccd8e  calls 0x0975b4
0ccd92  mov r13,r4
0ccd94  mov r12,r9
0ccd96  calls 0x09854e
0ccd9a  mov 0xd194,r4
0ccd9e  jmpr cc_UC,0x0cce4c
0ccda0  LAB_0ccda0: movb RL4,0x22bb
0ccda4  cmpb RL4,#0x0
0ccda6  jmpr cc_EQ,0x0cce42
0ccda8  jnb 0xfd30.0x9,0x0ccdb8
0ccdac  bset 0xfd5a.0x6
0ccdae  mov r4,#0x2244
0ccdb2  mov 0xd194,r4
0ccdb6  jmpr cc_UC,0x0cce4c
0ccdb8  LAB_0ccdb8: jnb 0xfd5a.0x6,0x0cce36
0ccdbc  mov r12,#0x659
0ccdc0  mov r13,#0x3d
0ccdc4  movbz r14,0xe2c0
0ccdc8  calls 0x0973ea
0ccdcc  mov r12,#0xafc
0ccdd0  mov r13,#0x3d
0ccdd4  movbz r14,0xe30e
0ccdd8  calls 0x09738c
0ccddc  mov r12,#0x1cca
0ccde0  mov r13,#0x3f
0ccde4  calls 0x0974f2
0ccde8  mov r9,r4
0ccdea  mov r12,0xd194
0ccdee  mov r13,0xd0aa
0ccdf2  shl r13,#0x2
0ccdf4  calls 0x099070
0ccdf8  cmp r4,r9
0ccdfa  jmpr cc_ULE,0x0cce28
0ccdfc  mov r4,0xd0aa
0cce00  shl r4,#0x2
0cce02  cmp r4,0xd194
0cce06  jmpr cc_NC,0x0cce18
0cce08  mov r12,0xd194
0cce0c  mov r13,r9
0cce0e  calls 0x09909e
0cce12  mov 0xd194,r4
0cce16  jmpr cc_UC,0x0cce4c
0cce18  LAB_0cce18: mov r12,0xd194
0cce1c  mov r13,r9
0cce1e  calls 0x09854e
0cce22  mov 0xd194,r4
0cce26  jmpr cc_UC,0x0cce4c
0cce28  LAB_0cce28: mov r4,0xd0aa
0cce2c  shl r4,#0x2
0cce2e  mov 0xd194,r4
0cce32  bclr 0xfd5a.0x6
0cce34  jmpr cc_UC,0x0cce4c
0cce36  LAB_0cce36: mov r4,0xd0aa
0cce3a  shl r4,#0x2
0cce3c  mov 0xd194,r4
0cce40  jmpr cc_UC,0x0cce4c
0cce42  LAB_0cce42: mov r4,0xd0aa
0cce46  shl r4,#0x2
0cce48  mov 0xd194,r4
0cce4c  LAB_0cce4c: mov r4,0xca80
0cce50  jnb r4.0x7,0x0ccec4
0cce54  jnb 0xfd30.0x8,0x0ccec4
0cce58  movb RL4,0x22b8
0cce5c  cmpb RL4,#0x0
0cce5e  jmpr cc_NE,0x0cce92
0cce60  mov r4,0xcab2
0cce64  cmp r4,0x1fee
0cce68  jmpr cc_ULE,0x0cce74
0cce6a  mov r5,0x1fee
0cce6e  mov 0xd194,r5
0cce72  jmpr cc_UC,0x0ccec4
0cce74  LAB_0cce74: mov r4,0xcab2
0cce78  cmp r4,0x1ff0
0cce7c  jmpr cc_NC,0x0cce88
0cce7e  mov r5,0x1ff0
0cce82  mov 0xd194,r5
0cce86  jmpr cc_UC,0x0ccec4
0cce88  LAB_0cce88: mov r4,0xcab2
0cce8c  mov 0xd194,r4
0cce90  jmpr cc_UC,0x0ccec4
0cce92  LAB_0cce92: mov r12,0x18b8
0cce96  mov r13,0xcab2
0cce9a  calls 0x098bee
0cce9e  mov r9,r4
0ccea0  cmp r9,0x1fee
0ccea4  jmpr cc_ULE,0x0cceb0
0ccea6  mov r4,0x1fee
0cceaa  mov 0xd194,r4
0cceae  jmpr cc_UC,0x0ccec4
0cceb0  LAB_0cceb0: cmp r9,0x1ff0
0cceb4  jmpr cc_NC,0x0ccec0
0cceb6  mov r4,0x1ff0
0cceba  mov 0xd194,r4
0ccebe  jmpr cc_UC,0x0ccec4
0ccec0  LAB_0ccec0: mov 0xd194,r9
0ccec4  LAB_0ccec4: mov r9,[r0+]
0ccec6  rets
*/
