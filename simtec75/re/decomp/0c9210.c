// obd_env_update @ 0c9210  (88 bytes)

/* updates 4-byte OBD similar-conditions operating envelope [rpm_min, load_min, rpm_max, load_max]
   at near ptr R12 (0xE33C/E340/E344/E348/E34C) from v_rpm32 and load 0xD6DF */

void obd_env_update(ushort param_1)

{
  ushort uVar1;
  
  uVar1 = param_1 + 2;
  if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0') {
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) = v_rpm32;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000);
    *(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = v_air_charge_pred._1_1_;
    *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000);
  }
  else {
    if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) < v_rpm32) {
      *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) = v_rpm32;
    }
    if (v_rpm32 < *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000)) {
      *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) = v_rpm32;
    }
    if (*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) < v_air_charge_pred._1_1_) {
      *(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = v_air_charge_pred._1_1_;
    }
    if (v_air_charge_pred._1_1_ < *(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000)) {
      *(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = v_air_charge_pred._1_1_;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0c9210  mov r13,r12
0c9212  add r13,#0x2
0c9214  movb RL1,[r13]
0c9216  jmpr cc_EQ,0x0c9252
0c9218  movb RL1,[r13]
0c921a  cmpb RL1,0xcada
0c921e  jmpr cc_NC,0x0c9224
0c9220  movb [r13],0xcada
0c9224  LAB_0c9224: movb RL1,[r12]
0c9226  cmpb RL1,0xcada
0c922a  jmpr cc_ULE,0x0c9230
0c922c  movb [r12],0xcada
0c9230  LAB_0c9230: mov r13,r12
0c9232  add r13,#0x3
0c9234  movb RL1,[r13]
0c9236  cmpb RL1,0xd6df
0c923a  jmpr cc_NC,0x0c9240
0c923c  movb [r13],0xd6df
0c9240  LAB_0c9240: mov r13,r12
0c9242  add r13,#0x1
0c9244  movb RL1,[r13]
0c9246  cmpb RL1,0xd6df
0c924a  jmpr cc_ULE,0x0c9266
0c924c  movb [r13],0xd6df
0c9250  rets
0c9252  LAB_0c9252: movb [r13],0xcada
0c9256  movb [r12],[r13]
0c9258  mov r13,r12
0c925a  add r13,#0x3
0c925c  movb [r13],0xd6df
0c9260  movb RL1,[r13]
0c9262  movb [r12+#0x1],RL1
0c9266  LAB_0c9266: rets
*/
