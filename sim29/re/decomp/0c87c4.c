// air_maf_lag_pi_gains_10ms @ 0c87c4  (96 bytes)

/* 10 ms (0c7d9a): computes MAF sensor PT1 lag 0xD09E from flow-indexed tau 0x934BA (0xFC8CA, fixes
   S75 0c4c08 bug) & exp gain 0x934C2, plus area PI gains 0xD0A0/0xD0A2 (0x9348E/0x9349A) */

void air_maf_lag_pi_gains_10ms(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  uVar3 = v_air_maf_pi_ref;
  uVar3 = lib_map1d_u16_x16(0x74ba,uVar3);
  uVar1 = DAT_00d0c6;
  uVar3 = lib_div_shl16_rnd_sat(uVar1 >> 1,uVar3);
  DAT_00d092 = uVar3;
  uVar3 = lib_map1d_u16_x16(0x74c2,uVar3);
  v_air_maf_lag_gain = uVar3;
  DAT_00d0a0 = 0;
  DAT_00d0a2 = 0;
  uVar1 = v_air_flags;
  if ((uVar1 & 0x800) != 0) {
    uVar2 = v_rpm_u8;
    uVar3 = v_air_pratio;
    uVar3 = lib_map2d_u16_x8y16(0x748e,uVar2,uVar3);
    DAT_00d0a0 = uVar3;
    uVar2 = v_rpm_u8;
    uVar3 = v_air_pratio;
    uVar3 = lib_map2d_u16_x8y16(0x749a,uVar2,uVar3);
    DAT_00d0a2 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0c87c4  mov r12,#0x74ba
0c87c8  mov r13,0xd0da
0c87cc  calls 0x097dbc
0c87d0  mov r13,r4
0c87d2  mov r12,0xd0c6
0c87d6  shr r12,#0x1
0c87d8  calls 0x098770
0c87dc  mov 0xd092,r4
0c87e0  mov r12,#0x74c2
0c87e4  mov r13,r4
0c87e6  calls 0x097dbc
0c87ea  mov 0xd09e,r4
0c87ee  mov 0xd0a0,0xff1c
0c87f2  mov 0xd0a2,0xff1c
0c87f6  jnb 0xfd4e.0xb,0x0c8822
0c87fa  mov r12,#0x748e
0c87fe  movbz r13,0xe2c0
0c8802  mov r14,0xd058
0c8806  calls 0x097b7c
0c880a  mov 0xd0a0,r4
0c880e  mov r12,#0x749a
0c8812  movbz r13,0xe2c0
0c8816  mov r14,0xd058
0c881a  calls 0x097b7c
0c881e  mov 0xd0a2,r4
0c8822  LAB_0c8822: rets
*/
