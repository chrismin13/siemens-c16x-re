// lib_sub_u16_s16_sat_u16 @ 099016  (28 bytes)

/* u16 a - s16 b -> u16, clamp 0..0xFFFF */

short lib_sub_u16_s16_sat_u16(ushort param_1,ushort param_2)

{
  if ((param_2 & 0x8000) == 0) {
    if (param_1 < param_2) {
      return 0;
    }
    return param_1 - param_2;
  }
  if (param_1 >= param_2) {
    return -1;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
099016  sub r12,r13
099018  jb r13.0xf,0x099022
09901c  jmpr cc_C,0x099028
09901e  mov r4,r12
099020  rets
099022  LAB_099022: jmpr cc_NC,0x09902c
099024  mov r4,r12
099026  rets
099028  LAB_099028: mov r4,#0x0
09902a  rets
09902c  LAB_09902c: mov r4,#0xffff
099030  rets
*/
