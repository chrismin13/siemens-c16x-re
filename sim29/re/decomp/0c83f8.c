// air_maf_model_err_calc @ 0c83f8  (58 bytes)

/* Segment (0c7c3e): lags modelled throttle airflow 0xD048 by MAF time constant 0xD09E ->
   0xD08A/0xD094, computes MAF-model error 0xD08C = 0xD0DA - 0xD08A */

void air_maf_model_err_calc(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  short sVar6;
  ushort uVar7;
  
  uVar3 = DAT_00d094;
  uVar2 = v_air_thr_flow;
  uVar5 = v_air_maf_lag_gain;
  uVar7 = lib_lerp_u16(uVar3,uVar2,uVar5);
  uVar4 = DAT_00d094;
  sVar1 = (uVar7 >> 1) + (uVar4 >> 1);
  v_air_thr_flow_lag = sVar1;
  DAT_00d094 = uVar7;
  uVar4 = v_air_flags;
  if ((uVar4 & 0x800) != 0) {
    sVar6 = v_air_maf_pi_ref;
    v_air_maf_err = -(sVar1 - sVar6);
  }
  return;
}


/* ---- disassembly ----
0c83f8  mov [-r0],r9
0c83fa  mov r12,0xd094
0c83fe  mov r13,0xd048
0c8402  mov r14,0xd09e
0c8406  calls 0x098580
0c840a  mov r9,r4
0c840c  mov r4,r9
0c840e  shr r4,#0x1
0c8410  mov r5,0xd094
0c8414  shr r5,#0x1
0c8416  add r4,r5
0c8418  mov 0xd08a,r4
0c841c  mov 0xd094,r9
0c8420  jnb 0xfd4e.0xb,0x0c842e
0c8424  sub r4,0xd0da
0c8428  neg r4
0c842a  mov 0xd08c,r4
0c842e  LAB_0c842e: mov r9,[r0+]
0c8430  rets
*/
