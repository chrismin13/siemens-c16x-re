// fuel_tc_idle_detect @ 0dce70  (162 bytes)

/* called by 0dc790: detects idle RPM oscillation/recovery during idle (0xFD30.10) using 0xD1B0 and
   ECT tables 0xFEED6/0xFEEE4 -> 0xFD8C.12/.14/.15 */

void fuel_tc_idle_detect(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined1 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar6 = v_eng_state_flags;
  if ((uVar6 & 0x400) == 0) {
    uVar6 = v_vss_tc_flags;
    v_vss_tc_flags = uVar6 & 0xefff;
  }
  else {
    uVar6 = v_idle_rpm_err;
    if ((short)uVar6 < 1) {
      sVar1 = v_idle_rpm_err;
      uVar6 = -((ushort)-sVar1 >> 2);
    }
    else {
      uVar6 = uVar6 >> 2;
    }
    uVar5 = v_vss_tc_flags;
    if ((uVar5 & 0x4000) == 0) {
      uVar4 = v_ect;
      lib_axis_set_a_u8(0x1607,0x3d,uVar4);
      uVar5 = lib_split1d_u8(0x2edc,0x3f);
      DAT_00d496 = (uVar5 & 0xff) << 1;
      uVar4 = lib_split1d_u8(0x2ee4,0x3f);
      DAT_00e3aa = uVar4;
      if ((short)uVar6 < 1) {
        uVar5 = v_vss_tc_flags;
        v_vss_tc_flags = uVar5 & 0x7fff;
      }
      else {
        uVar5 = v_vss_tc_flags;
        v_vss_tc_flags = uVar5 | 0x8000;
      }
    }
    uVar5 = v_vss_tc_flags;
    uVar3 = v_fuel_tc_flags;
    v_fuel_tc_flags = uVar3 & 0xfffe | uVar5 >> 0xf;
    if ((short)uVar6 < 1) {
      uVar6 = v_vss_tc_flags;
      v_vss_tc_flags = uVar6 & 0x7fff;
    }
    else {
      uVar6 = v_vss_tc_flags;
      v_vss_tc_flags = uVar6 | 0x8000;
    }
    cVar2 = DAT_00e3aa;
    if (cVar2 == '\0') {
      uVar6 = v_vss_tc_flags;
      v_vss_tc_flags = uVar6 | 0x1000;
    }
    else {
      uVar6 = PSW;
      if ((uVar6 & 1) != 0) {
        DAT_00e3aa = cVar2 + -1;
      }
      sVar1 = DAT_00d496;
      if (sVar1 == 0) {
        uVar6 = v_vss_tc_flags;
        v_vss_tc_flags = uVar6 | 0x1000;
      }
      else {
        DAT_00d496 = sVar1 + -1;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0dce70  mov [-r0],r9
0dce72  jnb 0xfd30.0xa,0x0dcf0c
0dce76  mov r4,0xd1b0
0dce7a  cmp r4,#0x0
0dce7c  jmpr cc_SLE,0x0dce84
0dce7e  mov r9,r4
0dce80  shr r9,#0x2
0dce82  jmpr cc_UC,0x0dce8e
0dce84  LAB_0dce84: mov r9,0xd1b0
0dce88  neg r9
0dce8a  shr r9,#0x2
0dce8c  neg r9
0dce8e  LAB_0dce8e: jb 0xfd8c.0xe,0x0dced0
0dce92  mov r12,#0x1607
0dce96  mov r13,#0x3d
0dce9a  movbz r14,0xe30e
0dce9e  calls 0x0973ea
0dcea2  mov r12,#0x2edc
0dcea6  mov r13,#0x3f
0dceaa  calls 0x0975ec
0dceae  movbz r4,RL4
0dceb0  shl r4,#0x1
0dceb2  mov 0xd496,r4
0dceb6  mov r12,#0x2ee4
0dceba  mov r13,#0x3f
0dcebe  calls 0x0975ec
0dcec2  movb 0xe3aa,RL4
0dcec6  cmp r9,#0x0
0dcec8  jmpr cc_SLE,0x0dcece
0dceca  bset 0xfd8c.0xf
0dcecc  jmpr cc_UC,0x0dced0
0dcece  LAB_0dcece: bclr 0xfd8c.0xf
0dced0  LAB_0dced0: bmov 0xfd8e.0x0,0xfd8c.0xf
0dced4  cmp r9,#0x0
0dced6  jmpr cc_SLE,0x0dcedc
0dced8  bset 0xfd8c.0xf
0dceda  jmpr cc_UC,0x0dcede
0dcedc  LAB_0dcedc: bclr 0xfd8c.0xf
0dcede  LAB_0dcede: movb RL4,0xe3aa
0dcee2  cmpb RL4,#0x0
0dcee4  jmpr cc_EQ,0x0dcf08
0dcee6  bcmp 0xfd8e.0x0,0xfd8c.0xf
0dceea  jnb 0xff10.0x0,0x0dcef4
0dceee  subb RL4,#0x1
0dcef0  movb 0xe3aa,RL4
0dcef4  LAB_0dcef4: mov r4,0xd496
0dcef8  cmp r4,#0x0
0dcefa  jmpr cc_EQ,0x0dcf04
0dcefc  sub r4,#0x1
0dcefe  mov 0xd496,r4
0dcf02  jmpr cc_UC,0x0dcf0e
0dcf04  LAB_0dcf04: bset 0xfd8c.0xc
0dcf06  jmpr cc_UC,0x0dcf0e
0dcf08  LAB_0dcf08: bset 0xfd8c.0xc
0dcf0a  jmpr cc_UC,0x0dcf0e
0dcf0c  LAB_0dcf0c: bclr 0xfd8c.0xc
0dcf0e  LAB_0dcf0e: mov r9,[r0+]
0dcf10  ret
*/
