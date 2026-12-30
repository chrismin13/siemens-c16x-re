// fuel_tc_cam_delta @ 0dcdce  (162 bytes)

/* called by 0dc790: when 0xFD8E.5 enabled (Caterham), computes intake/exhaust Ti-VCT cam-angle step
   terms 0xD4A0 (0xCB92) & 0xD4A8 (0xCCA8) with deadbands 0xFB462/0xFB452 */

void fuel_tc_cam_delta(void)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar6 = v_fuel_tc_flags;
  if ((uVar6 & 0x20) != 0) {
    bVar2 = v_cam_in_angle_act;
    bVar3 = DAT_00e3b1;
    iVar1 = (int)(short)((ushort)bVar2 - (ushort)bVar3) * (int)((short)DAT_0f1a1b << 1);
    uVar4 = lib_s32_to_s16_sat((short)iVar1,(short)((uint)iVar1 >> 0x10));
    uVar5 = lib_split1d_u16(0x3462,0x3e);
    uVar6 = uVar4;
    if ((short)uVar4 < 0) {
      uVar6 = -uVar4;
    }
    if (uVar6 < uVar5) {
      DAT_00d4a0 = 0;
    }
    else {
      DAT_00d4a0 = uVar4;
    }
    bVar2 = v_cam_ex_angle_act;
    bVar3 = DAT_00e3b4;
    iVar1 = (int)(short)((ushort)bVar3 - (ushort)bVar2) * (int)((short)DAT_0f1a1a << 1);
    uVar4 = lib_s32_to_s16_sat((short)iVar1,(short)((uint)iVar1 >> 0x10));
    uVar5 = lib_split1d_u16(0x3452,0x3e);
    uVar6 = uVar4;
    if ((short)uVar4 < 0) {
      uVar6 = -uVar4;
    }
    if (uVar6 < uVar5) {
      DAT_00d4a8 = 0;
    }
    else {
      DAT_00d4a8 = uVar4;
    }
  }
  return;
}


/* ---- disassembly ----
0dcdce  mov [-r0],r9
0dcdd0  jnb 0xfd8e.0x5,0x0dce6c
0dcdd4  movbz r12,0xcb92
0dcdd8  movbz r4,0xe3b1
0dcddc  sub r12,r4
0dcdde  movbs r4,0x1a1b
0dcde2  shl r4,#0x1
0dcde4  mul r12,r4
0dcde6  mov r13,0xfe0c
0dcdea  mov r12,0xfe0e
0dcdee  calls 0x098f22
0dcdf2  mov r9,r4
0dcdf4  mov r12,#0x3462
0dcdf8  mov r13,#0x3e
0dcdfc  calls 0x0975b4
0dce00  mov [-r0],r4
0dce02  cmp r9,#0x0
0dce04  jmpr cc_SGE,0x0dce0e
0dce06  jmpr cc_UC,0x0dce08
0dce08  LAB_0dce08: mov r4,r9
0dce0a  neg r4
0dce0c  jmpr cc_UC,0x0dce10
0dce0e  LAB_0dce0e: mov r4,r9
0dce10  LAB_0dce10: mov r5,[r0+]
0dce12  cmp r4,r5
0dce14  jmpr cc_NC,0x0dce1c
0dce16  mov 0xd4a0,0xff1c
0dce1a  jmpr cc_UC,0x0dce20
0dce1c  LAB_0dce1c: mov 0xd4a0,r9
0dce20  LAB_0dce20: movbz r4,0xcca8
0dce24  movbz r12,0xe3b4
0dce28  sub r12,r4
0dce2a  movbs r4,0x1a1a
0dce2e  shl r4,#0x1
0dce30  mul r12,r4
0dce32  mov r13,0xfe0c
0dce36  mov r12,0xfe0e
0dce3a  calls 0x098f22
0dce3e  mov r9,r4
0dce40  mov r12,#0x3452
0dce44  mov r13,#0x3e
0dce48  calls 0x0975b4
0dce4c  mov [-r0],r4
0dce4e  cmp r9,#0x0
0dce50  jmpr cc_SGE,0x0dce5a
0dce52  jmpr cc_UC,0x0dce54
0dce54  LAB_0dce54: mov r4,r9
0dce56  neg r4
0dce58  jmpr cc_UC,0x0dce5c
0dce5a  LAB_0dce5a: mov r4,r9
0dce5c  LAB_0dce5c: mov r5,[r0+]
0dce5e  cmp r4,r5
0dce60  jmpr cc_C,0x0dce68
0dce62  mov 0xd4a8,r9
0dce66  jmpr cc_UC,0x0dce6c
0dce68  LAB_0dce68: mov 0xd4a8,0xff1c
0dce6c  LAB_0dce6c: mov r9,[r0+]
0dce6e  ret
*/
