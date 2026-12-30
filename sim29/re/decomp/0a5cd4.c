// can_tx_280_cruise @ 0a5cd4  (372 bytes)

/* CAN1 TX 0x280 (50 ms, 8B, table 0x912D0[4]): packs cruise set speed 0xE490/100, cruise
   state/delta flags (0xE0B7/0xE0B8, hyst 0xF21CE, 0xC966.3), and 0xE121 */

void can_tx_280_cruise(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined1 uVar6;
  ushort uVar7;
  short sVar8;
  
  uVar6 = 0;
  uVar7 = v_vid_o2_flags;
  if ((uVar7 & 0x20) != 0) {
    uVar7 = DAT_00e490;
    if (uVar7 < 0x639c) {
      uVar7 = DAT_00e490;
      uVar6 = (undefined1)(uVar7 / 100);
    }
    else {
      uVar6 = 0xff;
    }
  }
  DAT_00c938 = uVar6;
  DAT_00c939 = 0;
  uVar7 = v_vid_o2_flags;
  if ((uVar7 & 0x20) != 0) {
    uVar7 = DAT_00fd6e;
    if ((uVar7 & 4) == 0) {
      uVar7 = DAT_00fd6e;
      if ((uVar7 & 8) != 0) {
        uVar4 = DAT_00e490;
        uVar5 = v_cru_vss_filt;
        uVar7 = lib_sub_u16_sat_s16(uVar4,uVar5);
        if ((short)uVar7 < 0) {
          uVar7 = -uVar7;
        }
        if (uVar7 < c_can_280_cru_hyst) {
          DAT_00e0b7 = 1;
        }
        else {
          uVar7 = DAT_00fd6e;
          if ((uVar7 & 0x2000) == 0) {
            uVar7 = DAT_00fd6e;
            if ((uVar7 & 0x8000) == 0) {
              uVar5 = v_cru_vss_filt;
              uVar4 = DAT_00e490;
              uVar7 = lib_sub_sat_u16(uVar5,uVar4);
              if (c_can_280_cru_hyst < uVar7) {
                DAT_00e0b7 = 4;
              }
              else {
                uVar4 = DAT_00e490;
                uVar5 = v_cru_vss_filt;
                uVar7 = lib_sub_sat_u16(uVar4,uVar5);
                if (c_can_280_cru_hyst < uVar7) {
                  DAT_00e0b7 = 5;
                }
              }
            }
            else {
              DAT_00e0b7 = 3;
            }
          }
          else {
            DAT_00e0b7 = 2;
          }
        }
      }
    }
    else {
      DAT_00e0b7 = 0;
    }
  }
  cVar2 = DAT_00e0b7;
  bVar1 = DAT_00c939;
  DAT_00c939 = bVar1 | cVar2 << 5;
  uVar7 = v_vid_o2_flags;
  if ((uVar7 & 0x20) != 0) {
    uVar7 = DAT_00fd6e;
    if ((uVar7 & 2) == 0) {
      uVar7 = DAT_00fd6e;
      if ((uVar7 & 4) == 0) {
        uVar7 = DAT_00fd6e;
        if (((uVar7 & 8) != 0) || (uVar7 = DAT_00fd6e, (uVar7 & 0x10) != 0)) {
          DAT_00e0b8 = 3;
        }
      }
      else {
        DAT_00e0b8 = 2;
      }
    }
    else {
      DAT_00e0b8 = 1;
    }
  }
  bVar3 = DAT_00e0b8;
  bVar1 = DAT_00c939;
  DAT_00c939 = bVar1 | (bVar3 & 3) << 3;
  uVar7 = v_vid_o2_flags;
  if (((uVar7 & 0x20) != 0) && (uVar7 = DAT_00fd6e, (uVar7 & 0x10) != 0)) {
    bVar1 = DAT_00c939;
    DAT_00c939 = bVar1 | 4;
  }
  uVar7 = v_vid_o2_flags;
  if ((uVar7 & 0x20) != 0) {
    uVar7 = DAT_00fd6e;
    if (((uVar7 & 8) == 0) && (uVar7 = DAT_00fd6e, (uVar7 & 0x10) == 0)) {
      sVar8 = 0;
    }
    else {
      sVar8 = 1;
    }
    uVar7 = v_can_tx_flags;
    v_can_tx_flags = uVar7 & 0xfff7 | sVar8 << 3;
  }
  uVar7 = v_can_tx_flags;
  if ((uVar7 & 8) != 0) {
    bVar1 = DAT_00c939;
    DAT_00c939 = bVar1 | 2;
  }
  uVar7 = v_inj_cut_flags;
  if ((uVar7 & 0x1000) == 0) {
    uVar6 = DAT_00e121;
  }
  else {
    uVar6 = 0xff;
  }
  DAT_00c93a = uVar6;
  DAT_00c93b = 0;
  DAT_00c93c = 0;
  DAT_00c93d = 0;
  DAT_00c93e = 0;
  DAT_00c93f = 0;
  return;
}


/* ---- disassembly ----
0a5cd4  mov [-r0],r9
0a5cd6  mov [-r0],r6
0a5cd8  movb RL6,#0x0
0a5cda  jnb 0xfd88.0x5,0x0a5d04
0a5cde  mov r4,0xe490
0a5ce2  cmp r4,#0x639c
0a5ce6  jmpr cc_C,0x0a5cee
0a5ce8  movb RL6,#0xff
0a5cec  jmpr cc_UC,0x0a5d04
0a5cee  LAB_0a5cee: mov r4,0xe490
0a5cf2  shr r4,#0x2
0a5cf4  mov r5,#0x19
0a5cf8  mov 0xfe0e,r4
0a5cfc  divu r5
0a5cfe  mov r4,0xfe0e
0a5d02  movb RL6,RL4
0a5d04  LAB_0a5d04: movb RL4,RL6
0a5d06  movb 0xc938,RL4
0a5d0a  movb 0xc939,0xff1c
0a5d0e  jnb 0xfd88.0x5,0x0a5d94
0a5d12  jb 0xfd6e.0x2,0x0a5d90
0a5d16  jnb 0xfd6e.0x3,0x0a5d94
0a5d1a  mov r12,0xe490
0a5d1e  mov r13,0xe4a2
0a5d22  calls 0x098ffa
0a5d26  mov r9,r4
0a5d28  cmp r9,#0x0
0a5d2a  jmpr cc_SGE,0x0a5d34
0a5d2c  jmpr cc_UC,0x0a5d2e
0a5d2e  LAB_0a5d2e: mov r4,r9
0a5d30  neg r4
0a5d32  jmpr cc_UC,0x0a5d36
0a5d34  LAB_0a5d34: mov r4,r9
0a5d36  LAB_0a5d36: cmp r4,0x21ce
0a5d3a  jmpr cc_NC,0x0a5d44
0a5d3c  movb RL4,#0x1
0a5d3e  movb 0xe0b7,RL4
0a5d42  jmpr cc_UC,0x0a5d94
0a5d44  LAB_0a5d44: jnb 0xfd6e.0xd,0x0a5d50
0a5d48  movb RL4,#0x2
0a5d4a  movb 0xe0b7,RL4
0a5d4e  jmpr cc_UC,0x0a5d94
0a5d50  LAB_0a5d50: jnb 0xfd6e.0xf,0x0a5d5c
0a5d54  movb RL4,#0x3
0a5d56  movb 0xe0b7,RL4
0a5d5a  jmpr cc_UC,0x0a5d94
0a5d5c  LAB_0a5d5c: mov r12,0xe4a2
0a5d60  mov r13,0xe490
0a5d64  calls 0x09909e
0a5d68  cmp r4,0x21ce
0a5d6c  jmpr cc_ULE,0x0a5d76
0a5d6e  movb RL4,#0x4
0a5d70  movb 0xe0b7,RL4
0a5d74  jmpr cc_UC,0x0a5d94
0a5d76  LAB_0a5d76: mov r12,0xe490
0a5d7a  mov r13,0xe4a2
0a5d7e  calls 0x09909e
0a5d82  cmp r4,0x21ce
0a5d86  jmpr cc_ULE,0x0a5d94
0a5d88  movb RL4,#0x5
0a5d8a  movb 0xe0b7,RL4
0a5d8e  jmpr cc_UC,0x0a5d94
0a5d90  LAB_0a5d90: movb 0xe0b7,0xff1c
0a5d94  LAB_0a5d94: movbz r4,0xe0b7
0a5d98  shl r4,#0x5
0a5d9a  orb 0xc939,RL4
0a5d9e  jnb 0xfd88.0x5,0x0a5dc8
0a5da2  jb 0xfd6e.0x1,0x0a5dc2
0a5da6  jnb 0xfd6e.0x2,0x0a5db2
0a5daa  movb RL4,#0x2
0a5dac  movb 0xe0b8,RL4
0a5db0  jmpr cc_UC,0x0a5dc8
0a5db2  LAB_0a5db2: jb 0xfd6e.0x3,0x0a5dba
0a5db6  jnb 0xfd6e.0x4,0x0a5dc8
0a5dba  LAB_0a5dba: movb RL4,#0x3
0a5dbc  movb 0xe0b8,RL4
0a5dc0  jmpr cc_UC,0x0a5dc8
0a5dc2  LAB_0a5dc2: movb RL4,#0x1
0a5dc4  movb 0xe0b8,RL4
0a5dc8  LAB_0a5dc8: movbz r4,0xe0b8
0a5dcc  shl r4,#0x3
0a5dce  andb RL4,#0x18
0a5dd2  orb 0xc939,RL4
0a5dd6  jnb 0xfd88.0x5,0x0a5de4
0a5dda  jnb 0xfd6e.0x4,0x0a5de4
0a5dde  movb RL4,#0x4
0a5de0  orb 0xc939,RL4
0a5de4  LAB_0a5de4: jnb 0xfd88.0x5,0x0a5e0c
0a5de8  jb 0xfd6e.0x3,0x0a5df4
0a5dec  jmpr cc_UC,0x0a5dee
0a5dee  LAB_0a5dee: jb 0xfd6e.0x4,0x0a5df4
0a5df2  jmpr cc_UC,0x0a5df8
0a5df4  LAB_0a5df4: mov r4,#0x1
0a5df6  jmpr cc_UC,0x0a5dfa
0a5df8  LAB_0a5df8: mov r4,#0x0
0a5dfa  LAB_0a5dfa: and r4,#0x1
0a5dfc  shl r4,#0x3
0a5dfe  mov r5,0xc966
0a5e02  and r5,#0xfff7
0a5e06  or r5,r4
0a5e08  mov 0xc966,r5
0a5e0c  LAB_0a5e0c: mov r4,0xc966
0a5e10  jnb r4.0x3,0x0a5e1a
0a5e14  movb RL4,#0x2
0a5e16  orb 0xc939,RL4
0a5e1a  LAB_0a5e1a: jnb 0xfd3e.0xc,0x0a5e24
0a5e1e  movb RL6,#0xff
0a5e22  jmpr cc_UC,0x0a5e28
0a5e24  LAB_0a5e24: movb RL6,0xe121
0a5e28  LAB_0a5e28: movb RL4,RL6
0a5e2a  movb 0xc93a,RL4
0a5e2e  movb 0xc93b,0xff1c
0a5e32  movb 0xc93c,0xff1c
0a5e36  movb 0xc93d,0xff1c
0a5e3a  movb 0xc93e,0xff1c
0a5e3e  movb 0xc93f,0xff1c
0a5e42  mov r6,[r0+]
0a5e44  mov r9,[r0+]
0a5e46  rets
*/
