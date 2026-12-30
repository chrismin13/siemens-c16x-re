// lib_div_s16_u16_rnd @ 0987fa  (72 bytes)

/* s16 a / u16 b (DIVU), rounded half away from zero, clamp s16 */

ushort lib_div_s16_u16_rnd(ushort param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  if ((param_1 & 0x8000) != 0) {
    uVar2 = -param_1 / param_2;
    uVar1 = -param_1 % param_2;
    if (param_2 != 0) {
      if (param_2 - uVar1 <= uVar1) {
        uVar2 = uVar2 + 1;
      }
      return -uVar2;
    }
    return 0x8000;
  }
  uVar2 = param_1 / param_2;
  if (param_2 != 0) {
    if (param_2 - param_1 % param_2 <= param_1 % param_2) {
      uVar2 = uVar2 + 1;
    }
    return uVar2;
  }
  return 0x7fff;
}


/* ---- disassembly ----
0987fa  jnb r12.0xf,0x098822
0987fe  neg r12
098800  mov 0xfe0e,r12
098804  divu r13
098806  jmpr cc_V,0x09881c
098808  mov r4,0xfe0e
09880c  sub r13,0xfe0c
098810  cmp r13,0xfe0c
098814  jmpr cc_UGT,0x098818
098816  add r4,#0x1
098818  LAB_098818: neg r4
09881a  rets
09881c  LAB_09881c: mov r4,#0x8000
098820  rets
098822  LAB_098822: mov 0xfe0e,r12
098826  divu r13
098828  jmpr cc_V,0x09883c
09882a  mov r4,0xfe0e
09882e  sub r13,0xfe0c
098832  cmp r13,0xfe0c
098836  jmpr cc_UGT,0x09883a
098838  add r4,#0x1
09883a  LAB_09883a: rets
09883c  LAB_09883c: mov r4,#0x7fff
098840  rets
*/
