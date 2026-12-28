// lib_pad_0a3000 @ 0a3000  (2 bytes)

/* Two filler bytes before the library, not a function */

void lib_pad_0a3000(ushort param_1,byte param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar2 = (byte *)(param_1 + 1);
  pbVar1 = (byte *)(param_1 + *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000));
  pbVar4 = pbVar1;
  if ((param_2 < *pbVar1) && (pbVar4 = pbVar2, param_2 != *pbVar2 && *pbVar2 <= param_2)) {
    do {
      pbVar3 = pbVar1;
      pbVar1 = pbVar3 + -1;
    } while (param_2 < *pbVar1);
    pbVar4 = pbVar1;
    if (param_2 != *pbVar1) {
      v_lib_axis_a_idx = (char)pbVar1 - (char)pbVar2;
      v_lib_axis_a_frac =
           (short)(((uint)(byte)(param_2 - *pbVar1) << 0x10) /
                  (uint)(byte)(*(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) - *pbVar1));
      DPP0 = 0x1c;
      return;
    }
  }
  v_lib_axis_a_idx = (char)pbVar4 - (char)pbVar2;
  v_lib_axis_a_frac = 0;
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a3000  add r0,r0
*/
