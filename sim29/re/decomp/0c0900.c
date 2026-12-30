// obd_m06_kwp_fmt @ 0c0900  (1540 bytes)

/* Legacy ISO-9141/KWP Mode $06 6-byte test-result formatter (calls readiness cb via 0df536 & scales
   via 0bd840) [unused] */

void obd_m06_kwp_fmt(undefined1 param_1,ushort param_2,ushort param_3,undefined2 unaff_00000000,
                    undefined2 unaff_00000002,undefined2 unaff_00000004,undefined2 unaff_00000006,
                    undefined1 unaff_00000008,char unaff_0000000e)

{
  undefined2 uVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 local_8;
  undefined1 local_7;
  
  *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0;
  cVar2 = DAT_00e1b6;
  if (cVar2 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0x46;
    *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 1;
    DAT_00e1b6 = 1;
    DAT_00e1b5 = 1;
    param_2 = param_2 + 1;
  }
  uVar3 = param_2 + 1;
  *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
  cVar2 = sys_call_far_r4r5();
  if (cVar2 == '\0') {
    if (unaff_00000000._1_1_ == -0x80) {
      uVar4 = param_2 + 2;
      *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = (byte)unaff_00000000 | 0x80;
      if (unaff_0000000e == '\x02') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000004,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\0') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000004,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\x03') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000004,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\x01') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000004,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = 0xff;
      }
      *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) + '\x06';
    }
    else if (unaff_00000000._1_1_ == '\0') {
      uVar4 = param_2 + 2;
      *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = (byte)unaff_00000000;
      if (unaff_0000000e == '\x02') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000006,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\0') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000006,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\x03') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000006,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\x01') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000006,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = 0xff;
      }
      *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) + '\x06';
    }
    else if (unaff_00000000._1_1_ == -1) {
      uVar4 = param_2 + 2;
      *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = (byte)unaff_00000000 | 0x80;
      if (unaff_0000000e == '\x02') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000004,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\0') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000004,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\x03') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000004,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\x01') {
        uVar3 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000004,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = local_8;
      }
      else {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = 0xff;
      }
      *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) + '\x06';
      *(undefined1 *)((uint3)(param_2 + 6 & 0x3fff) + 0xf0000) = param_1;
      uVar3 = param_2 + 8;
      *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) = (byte)unaff_00000000;
      if (unaff_0000000e == '\x02') {
        uVar4 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 9 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000006,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(param_2 + 10 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 0xb & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\0') {
        uVar4 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 9 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000006,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(param_2 + 10 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 0xb & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\x03') {
        uVar4 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 9 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000006,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        local_7 = (undefined1)((ushort)uVar1 >> 8);
        *(undefined1 *)((uint3)(param_2 + 10 & 0x3fff) + 0xf0000) = local_7;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 0xb & 0x3fff) + 0xf0000) = local_8;
      }
      else if (unaff_0000000e == '\x01') {
        uVar4 = obd_val_read_scale(unaff_00000002,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 9 & 0x3fff) + 0xf0000) = local_8;
        uVar3 = obd_val_read_scale(unaff_00000006,unaff_00000008);
        uVar1 = *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(param_2 + 10 & 0x3fff) + 0xf0000) = 0;
        local_8 = (undefined1)uVar1;
        *(undefined1 *)((uint3)(param_2 + 0xb & 0x3fff) + 0xf0000) = local_8;
      }
      else {
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 9 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 10 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(param_2 + 0xb & 0x3fff) + 0xf0000) = 0xff;
      }
      *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) + '\x06';
    }
    else {
      *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0xff;
      *(undefined1 *)((uint3)(param_2 + 2 & 0x3fff) + 0xf0000) = 0xff;
      *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = 0xff;
      *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0xff;
      *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = 0xff;
      *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) + '\x06';
    }
  }
  else {
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = (byte)unaff_00000000;
    *(undefined1 *)((uint3)(param_2 + 2 & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(param_2 + 3 & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(param_2 + 5 & 0x3fff) + 0xf0000) = 0;
    *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(param_3 & 0x3fff) + 0xf0000) + '\x06';
  }
  return;
}


/* ---- disassembly ----
0c0900  mov [-r0],r9
0c0902  mov [-r0],r8
0c0904  mov [-r0],r6
0c0906  sub r0,#0x2
0c0908  mov r6,r12
0c090a  mov r8,r14
0c090c  mov r9,r13
0c090e  movb RL4,#0x0
0c0910  movb [r8],RL4
0c0912  movb RL4,0xe1b6
0c0916  cmpb RL4,#0x0
0c0918  jmpr cc_NE,0x0c0932
0c091a  movb RL5,#0x46
0c091e  mov r4,r9
0c0920  add r9,#0x1
0c0922  movb [r4],RL5
0c0924  movb RL4,#0x1
0c0926  movb [r8],RL4
0c0928  movb 0xe1b6,RL4
0c092c  movb RL3,#0x1
0c092e  movb 0xe1b5,RL3
0c0932  LAB_0c0932: mov r4,r9
0c0934  add r9,#0x1
0c0936  movb [r4],RL6
0c0938  mov r4,[r0+#0x12]
0c093c  mov r5,[r0+#0x14]
0c0940  calls 0x0df536
0c0944  cmpb RL4,#0x0
0c0946  jmpa cc_NE,0x0c0ed0
0c094a  movb RL4,[r0+#0x9]
0c094e  cmpb RL4,#0x80
0c0952  jmpr cc_EQ,0x0c0966
0c0954  cmpb RL4,#0x0
0c0956  jmpa cc_EQ,0x0c0ab8
0c095a  cmpb RL4,#0xff
0c095e  jmpa cc_EQ,0x0c0c0a
0c0962  jmpa cc_UC,0x0c0ea6
0c0966  LAB_0c0966: movb RL4,[r0+#0x8]
0c096a  movb RL5,[r0+#0x9]
0c096e  orb RL4,RL5
0c0970  mov r5,r9
0c0972  add r9,#0x1
0c0974  movb [r5],RL4
0c0976  movb RL4,[r0+#0x16]
0c097a  cmpb RL4,#0x2
0c097c  jmpr cc_EQ,0x0c098e
0c097e  cmpb RL4,#0x0
0c0980  jmpr cc_EQ,0x0c09d0
0c0982  cmpb RL4,#0x3
0c0984  jmpr cc_EQ,0x0c0a0e
0c0986  cmpb RL4,#0x1
0c0988  jmpr cc_EQ,0x0c0a50
0c098a  jmpa cc_UC,0x0c0a92
0c098e  LAB_0c098e: mov r12,[r0+#0xa]
0c0992  movb RL4,[r0+#0x10]
0c0996  movbz r13,RL4
0c0998  calls 0x0bd840
0c099c  mov [r0],[r4]
0c099e  movb RL4,[r0+#0x1]
0c09a2  mov r5,r9
0c09a4  add r9,#0x1
0c09a6  movb [r5],RL4
0c09a8  mov r4,r9
0c09aa  add r9,#0x1
0c09ac  movb [r4],[r0]
0c09ae  mov r12,[r0+#0xc]
0c09b2  movb RL4,[r0+#0x10]
0c09b6  movbz r13,RL4
0c09b8  calls 0x0bd840
0c09bc  mov [r0],[r4]
0c09be  movb RL4,[r0+#0x1]
0c09c2  mov r5,r9
0c09c4  add r9,#0x1
0c09c6  movb [r5],RL4
0c09c8  mov r4,r9
0c09ca  add r9,#0x1
0c09cc  movb [r4],[r0]
0c09ce  jmpr cc_UC,0x0c0aae
0c09d0  LAB_0c09d0: mov r12,[r0+#0xa]
0c09d4  movb RL4,[r0+#0x10]
0c09d8  movbz r13,RL4
0c09da  calls 0x0bd840
0c09de  mov [r0],[r4]
0c09e0  movb RL4,#0x0
0c09e2  mov r5,r9
0c09e4  add r9,#0x1
0c09e6  movb [r5],RL4
0c09e8  mov r4,r9
0c09ea  add r9,#0x1
0c09ec  movb [r4],[r0]
0c09ee  mov r12,[r0+#0xc]
0c09f2  movb RL4,[r0+#0x10]
0c09f6  movbz r13,RL4
0c09f8  calls 0x0bd840
0c09fc  mov [r0],[r4]
0c09fe  movb RL4,#0x0
0c0a00  mov r5,r9
0c0a02  add r9,#0x1
0c0a04  movb [r5],RL4
0c0a06  mov r4,r9
0c0a08  add r9,#0x1
0c0a0a  movb [r4],[r0]
0c0a0c  jmpr cc_UC,0x0c0aae
0c0a0e  LAB_0c0a0e: mov r12,[r0+#0xa]
0c0a12  movb RL4,[r0+#0x10]
0c0a16  movbz r13,RL4
0c0a18  calls 0x0bd840
0c0a1c  mov [r0],[r4]
0c0a1e  movb RL4,[r0+#0x1]
0c0a22  mov r5,r9
0c0a24  add r9,#0x1
0c0a26  movb [r5],RL4
0c0a28  mov r4,r9
0c0a2a  add r9,#0x1
0c0a2c  movb [r4],[r0]
0c0a2e  mov r12,[r0+#0xc]
0c0a32  movb RL4,[r0+#0x10]
0c0a36  movbz r13,RL4
0c0a38  calls 0x0bd840
0c0a3c  mov [r0],[r4]
0c0a3e  movb RL4,[r0+#0x1]
0c0a42  mov r5,r9
0c0a44  add r9,#0x1
0c0a46  movb [r5],RL4
0c0a48  mov r4,r9
0c0a4a  add r9,#0x1
0c0a4c  movb [r4],[r0]
0c0a4e  jmpr cc_UC,0x0c0aae
0c0a50  LAB_0c0a50: mov r12,[r0+#0xa]
0c0a54  movb RL4,[r0+#0x10]
0c0a58  movbz r13,RL4
0c0a5a  calls 0x0bd840
0c0a5e  mov [r0],[r4]
0c0a60  movb RL4,#0x0
0c0a62  mov r5,r9
0c0a64  add r9,#0x1
0c0a66  movb [r5],RL4
0c0a68  movb RL4,[r0]
0c0a6a  mov r5,r9
0c0a6c  add r9,#0x1
0c0a6e  movb [r5],RL4
0c0a70  mov r12,[r0+#0xc]
0c0a74  movb RL4,[r0+#0x10]
0c0a78  movbz r13,RL4
0c0a7a  calls 0x0bd840
0c0a7e  mov [r0],[r4]
0c0a80  movb RL4,#0x0
0c0a82  mov r5,r9
0c0a84  add r9,#0x1
0c0a86  movb [r5],RL4
0c0a88  movb RL4,[r0]
0c0a8a  mov r5,r9
0c0a8c  add r9,#0x1
0c0a8e  movb [r5],RL4
0c0a90  jmpr cc_UC,0x0c0aae
0c0a92  LAB_0c0a92: movb RL4,#0xff
0c0a96  mov r5,r9
0c0a98  add r9,#0x1
0c0a9a  movb [r5],RL4
0c0a9c  mov r5,r9
0c0a9e  add r9,#0x1
0c0aa0  movb [r5],RL4
0c0aa2  mov r5,r9
0c0aa4  add r9,#0x1
0c0aa6  movb [r5],RL4
0c0aa8  mov r5,r9
0c0aaa  add r9,#0x1
0c0aac  movb [r5],RL4
0c0aae  LAB_0c0aae: movb RL4,[r8]
0c0ab0  addb RL4,#0x6
0c0ab2  movb [r8],RL4
0c0ab4  jmpa cc_UC,0x0c0efa
0c0ab8  LAB_0c0ab8: movb RL4,[r0+#0x8]
0c0abc  movb RL5,[r0+#0x9]
0c0ac0  orb RL4,RL5
0c0ac2  mov r5,r9
0c0ac4  add r9,#0x1
0c0ac6  movb [r5],RL4
0c0ac8  movb RL4,[r0+#0x16]
0c0acc  cmpb RL4,#0x2
0c0ace  jmpr cc_EQ,0x0c0ae0
0c0ad0  cmpb RL4,#0x0
0c0ad2  jmpr cc_EQ,0x0c0b22
0c0ad4  cmpb RL4,#0x3
0c0ad6  jmpr cc_EQ,0x0c0b60
0c0ad8  cmpb RL4,#0x1
0c0ada  jmpr cc_EQ,0x0c0ba2
0c0adc  jmpa cc_UC,0x0c0be4
0c0ae0  LAB_0c0ae0: mov r12,[r0+#0xa]
0c0ae4  movb RL4,[r0+#0x10]
0c0ae8  movbz r13,RL4
0c0aea  calls 0x0bd840
0c0aee  mov [r0],[r4]
0c0af0  movb RL4,[r0+#0x1]
0c0af4  mov r5,r9
0c0af6  add r9,#0x1
0c0af8  movb [r5],RL4
0c0afa  mov r4,r9
0c0afc  add r9,#0x1
0c0afe  movb [r4],[r0]
0c0b00  mov r12,[r0+#0xe]
0c0b04  movb RL4,[r0+#0x10]
0c0b08  movbz r13,RL4
0c0b0a  calls 0x0bd840
0c0b0e  mov [r0],[r4]
0c0b10  movb RL4,[r0+#0x1]
0c0b14  mov r5,r9
0c0b16  add r9,#0x1
0c0b18  movb [r5],RL4
0c0b1a  mov r4,r9
0c0b1c  add r9,#0x1
0c0b1e  movb [r4],[r0]
0c0b20  jmpr cc_UC,0x0c0c00
0c0b22  LAB_0c0b22: mov r12,[r0+#0xa]
0c0b26  movb RL4,[r0+#0x10]
0c0b2a  movbz r13,RL4
0c0b2c  calls 0x0bd840
0c0b30  mov [r0],[r4]
0c0b32  movb RL4,#0x0
0c0b34  mov r5,r9
0c0b36  add r9,#0x1
0c0b38  movb [r5],RL4
0c0b3a  mov r4,r9
0c0b3c  add r9,#0x1
0c0b3e  movb [r4],[r0]
0c0b40  mov r12,[r0+#0xe]
0c0b44  movb RL4,[r0+#0x10]
0c0b48  movbz r13,RL4
0c0b4a  calls 0x0bd840
0c0b4e  mov [r0],[r4]
0c0b50  movb RL4,#0x0
0c0b52  mov r5,r9
0c0b54  add r9,#0x1
0c0b56  movb [r5],RL4
0c0b58  mov r4,r9
0c0b5a  add r9,#0x1
0c0b5c  movb [r4],[r0]
0c0b5e  jmpr cc_UC,0x0c0c00
0c0b60  LAB_0c0b60: mov r12,[r0+#0xa]
0c0b64  movb RL4,[r0+#0x10]
0c0b68  movbz r13,RL4
0c0b6a  calls 0x0bd840
0c0b6e  mov [r0],[r4]
0c0b70  movb RL4,[r0+#0x1]
0c0b74  mov r5,r9
0c0b76  add r9,#0x1
0c0b78  movb [r5],RL4
0c0b7a  mov r4,r9
0c0b7c  add r9,#0x1
0c0b7e  movb [r4],[r0]
0c0b80  mov r12,[r0+#0xe]
0c0b84  movb RL4,[r0+#0x10]
0c0b88  movbz r13,RL4
0c0b8a  calls 0x0bd840
0c0b8e  mov [r0],[r4]
0c0b90  movb RL4,[r0+#0x1]
0c0b94  mov r5,r9
0c0b96  add r9,#0x1
0c0b98  movb [r5],RL4
0c0b9a  mov r4,r9
0c0b9c  add r9,#0x1
0c0b9e  movb [r4],[r0]
0c0ba0  jmpr cc_UC,0x0c0c00
0c0ba2  LAB_0c0ba2: mov r12,[r0+#0xa]
0c0ba6  movb RL4,[r0+#0x10]
0c0baa  movbz r13,RL4
0c0bac  calls 0x0bd840
0c0bb0  mov [r0],[r4]
0c0bb2  movb RL4,#0x0
0c0bb4  mov r5,r9
0c0bb6  add r9,#0x1
0c0bb8  movb [r5],RL4
0c0bba  movb RL4,[r0]
0c0bbc  mov r5,r9
0c0bbe  add r9,#0x1
0c0bc0  movb [r5],RL4
0c0bc2  mov r12,[r0+#0xe]
0c0bc6  movb RL4,[r0+#0x10]
0c0bca  movbz r13,RL4
0c0bcc  calls 0x0bd840
0c0bd0  mov [r0],[r4]
0c0bd2  movb RL4,#0x0
0c0bd4  mov r5,r9
0c0bd6  add r9,#0x1
0c0bd8  movb [r5],RL4
0c0bda  movb RL4,[r0]
0c0bdc  mov r5,r9
0c0bde  add r9,#0x1
0c0be0  movb [r5],RL4
0c0be2  jmpr cc_UC,0x0c0c00
0c0be4  LAB_0c0be4: movb RL4,#0xff
0c0be8  mov r5,r9
0c0bea  add r9,#0x1
0c0bec  movb [r5],RL4
0c0bee  mov r5,r9
0c0bf0  add r9,#0x1
0c0bf2  movb [r5],RL4
0c0bf4  mov r5,r9
0c0bf6  add r9,#0x1
0c0bf8  movb [r5],RL4
0c0bfa  mov r5,r9
0c0bfc  add r9,#0x1
0c0bfe  movb [r5],RL4
0c0c00  LAB_0c0c00: movb RL4,[r8]
0c0c02  addb RL4,#0x6
0c0c04  movb [r8],RL4
0c0c06  jmpa cc_UC,0x0c0efa
0c0c0a  LAB_0c0c0a: movb RL4,[r0+#0x8]
0c0c0e  orb RL4,#0x80
0c0c12  mov r5,r9
0c0c14  add r9,#0x1
0c0c16  movb [r5],RL4
0c0c18  movb RL4,[r0+#0x16]
0c0c1c  cmpb RL4,#0x2
0c0c1e  jmpr cc_EQ,0x0c0c30
0c0c20  cmpb RL4,#0x0
0c0c22  jmpr cc_EQ,0x0c0c72
0c0c24  cmpb RL4,#0x3
0c0c26  jmpr cc_EQ,0x0c0cb0
0c0c28  cmpb RL4,#0x1
0c0c2a  jmpr cc_EQ,0x0c0cf2
0c0c2c  jmpa cc_UC,0x0c0d34
0c0c30  LAB_0c0c30: mov r12,[r0+#0xa]
0c0c34  movb RL4,[r0+#0x10]
0c0c38  movbz r13,RL4
0c0c3a  calls 0x0bd840
0c0c3e  mov [r0],[r4]
0c0c40  movb RL4,[r0+#0x1]
0c0c44  mov r5,r9
0c0c46  add r9,#0x1
0c0c48  movb [r5],RL4
0c0c4a  mov r4,r9
0c0c4c  add r9,#0x1
0c0c4e  movb [r4],[r0]
0c0c50  mov r12,[r0+#0xc]
0c0c54  movb RL4,[r0+#0x10]
0c0c58  movbz r13,RL4
0c0c5a  calls 0x0bd840
0c0c5e  mov [r0],[r4]
0c0c60  movb RL4,[r0+#0x1]
0c0c64  mov r5,r9
0c0c66  add r9,#0x1
0c0c68  movb [r5],RL4
0c0c6a  mov r4,r9
0c0c6c  add r9,#0x1
0c0c6e  movb [r4],[r0]
0c0c70  jmpr cc_UC,0x0c0d50
0c0c72  LAB_0c0c72: mov r12,[r0+#0xa]
0c0c76  movb RL4,[r0+#0x10]
0c0c7a  movbz r13,RL4
0c0c7c  calls 0x0bd840
0c0c80  mov [r0],[r4]
0c0c82  movb RL4,#0x0
0c0c84  mov r5,r9
0c0c86  add r9,#0x1
0c0c88  movb [r5],RL4
0c0c8a  mov r4,r9
0c0c8c  add r9,#0x1
0c0c8e  movb [r4],[r0]
0c0c90  mov r12,[r0+#0xc]
0c0c94  movb RL4,[r0+#0x10]
0c0c98  movbz r13,RL4
0c0c9a  calls 0x0bd840
0c0c9e  mov [r0],[r4]
0c0ca0  movb RL4,#0x0
0c0ca2  mov r5,r9
0c0ca4  add r9,#0x1
0c0ca6  movb [r5],RL4
0c0ca8  mov r4,r9
0c0caa  add r9,#0x1
0c0cac  movb [r4],[r0]
0c0cae  jmpr cc_UC,0x0c0d50
0c0cb0  LAB_0c0cb0: mov r12,[r0+#0xa]
0c0cb4  movb RL4,[r0+#0x10]
0c0cb8  movbz r13,RL4
0c0cba  calls 0x0bd840
0c0cbe  mov [r0],[r4]
0c0cc0  movb RL4,[r0+#0x1]
0c0cc4  mov r5,r9
0c0cc6  add r9,#0x1
0c0cc8  movb [r5],RL4
0c0cca  mov r4,r9
0c0ccc  add r9,#0x1
0c0cce  movb [r4],[r0]
0c0cd0  mov r12,[r0+#0xc]
0c0cd4  movb RL4,[r0+#0x10]
0c0cd8  movbz r13,RL4
0c0cda  calls 0x0bd840
0c0cde  mov [r0],[r4]
0c0ce0  movb RL4,[r0+#0x1]
0c0ce4  mov r5,r9
0c0ce6  add r9,#0x1
0c0ce8  movb [r5],RL4
0c0cea  mov r4,r9
0c0cec  add r9,#0x1
0c0cee  movb [r4],[r0]
0c0cf0  jmpr cc_UC,0x0c0d50
0c0cf2  LAB_0c0cf2: mov r12,[r0+#0xa]
0c0cf6  movb RL4,[r0+#0x10]
0c0cfa  movbz r13,RL4
0c0cfc  calls 0x0bd840
0c0d00  mov [r0],[r4]
0c0d02  movb RL4,#0x0
0c0d04  mov r5,r9
0c0d06  add r9,#0x1
0c0d08  movb [r5],RL4
0c0d0a  movb RL4,[r0]
0c0d0c  mov r5,r9
0c0d0e  add r9,#0x1
0c0d10  movb [r5],RL4
0c0d12  mov r12,[r0+#0xc]
0c0d16  movb RL4,[r0+#0x10]
0c0d1a  movbz r13,RL4
0c0d1c  calls 0x0bd840
0c0d20  mov [r0],[r4]
0c0d22  movb RL4,#0x0
0c0d24  mov r5,r9
0c0d26  add r9,#0x1
0c0d28  movb [r5],RL4
0c0d2a  movb RL4,[r0]
0c0d2c  mov r5,r9
0c0d2e  add r9,#0x1
0c0d30  movb [r5],RL4
0c0d32  jmpr cc_UC,0x0c0d50
0c0d34  LAB_0c0d34: movb RL4,#0xff
0c0d38  mov r5,r9
0c0d3a  add r9,#0x1
0c0d3c  movb [r5],RL4
0c0d3e  mov r5,r9
0c0d40  add r9,#0x1
0c0d42  movb [r5],RL4
0c0d44  mov r5,r9
0c0d46  add r9,#0x1
0c0d48  movb [r5],RL4
0c0d4a  mov r5,r9
0c0d4c  add r9,#0x1
0c0d4e  movb [r5],RL4
0c0d50  LAB_0c0d50: movb RL4,[r8]
0c0d52  addb RL4,#0x6
0c0d54  movb [r8],RL4
0c0d56  mov r4,r9
0c0d58  add r9,#0x1
0c0d5a  movb [r4],RL6
0c0d5c  movb RL4,[r0+#0x8]
0c0d60  mov r5,r9
0c0d62  add r9,#0x1
0c0d64  movb [r5],RL4
0c0d66  movb RL4,[r0+#0x16]
0c0d6a  cmpb RL4,#0x2
0c0d6c  jmpr cc_EQ,0x0c0d7e
0c0d6e  cmpb RL4,#0x0
0c0d70  jmpr cc_EQ,0x0c0dc0
0c0d72  cmpb RL4,#0x3
0c0d74  jmpr cc_EQ,0x0c0dfe
0c0d76  cmpb RL4,#0x1
0c0d78  jmpr cc_EQ,0x0c0e40
0c0d7a  jmpa cc_UC,0x0c0e82
0c0d7e  LAB_0c0d7e: mov r12,[r0+#0xa]
0c0d82  movb RL4,[r0+#0x10]
0c0d86  movbz r13,RL4
0c0d88  calls 0x0bd840
0c0d8c  mov [r0],[r4]
0c0d8e  movb RL4,[r0+#0x1]
0c0d92  mov r5,r9
0c0d94  add r9,#0x1
0c0d96  movb [r5],RL4
0c0d98  mov r4,r9
0c0d9a  add r9,#0x1
0c0d9c  movb [r4],[r0]
0c0d9e  mov r12,[r0+#0xe]
0c0da2  movb RL4,[r0+#0x10]
0c0da6  movbz r13,RL4
0c0da8  calls 0x0bd840
0c0dac  mov [r0],[r4]
0c0dae  movb RL4,[r0+#0x1]
0c0db2  mov r5,r9
0c0db4  add r9,#0x1
0c0db6  movb [r5],RL4
0c0db8  mov r4,r9
0c0dba  add r9,#0x1
0c0dbc  movb [r4],[r0]
0c0dbe  jmpr cc_UC,0x0c0e9e
0c0dc0  LAB_0c0dc0: mov r12,[r0+#0xa]
0c0dc4  movb RL4,[r0+#0x10]
0c0dc8  movbz r13,RL4
0c0dca  calls 0x0bd840
0c0dce  mov [r0],[r4]
0c0dd0  movb RL4,#0x0
0c0dd2  mov r5,r9
0c0dd4  add r9,#0x1
0c0dd6  movb [r5],RL4
0c0dd8  mov r4,r9
0c0dda  add r9,#0x1
0c0ddc  movb [r4],[r0]
0c0dde  mov r12,[r0+#0xe]
0c0de2  movb RL4,[r0+#0x10]
0c0de6  movbz r13,RL4
0c0de8  calls 0x0bd840
0c0dec  mov [r0],[r4]
0c0dee  movb RL4,#0x0
0c0df0  mov r5,r9
0c0df2  add r9,#0x1
0c0df4  movb [r5],RL4
0c0df6  mov r4,r9
0c0df8  add r9,#0x1
0c0dfa  movb [r4],[r0]
0c0dfc  jmpr cc_UC,0x0c0e9e
0c0dfe  LAB_0c0dfe: mov r12,[r0+#0xa]
0c0e02  movb RL4,[r0+#0x10]
0c0e06  movbz r13,RL4
0c0e08  calls 0x0bd840
0c0e0c  mov [r0],[r4]
0c0e0e  movb RL4,[r0+#0x1]
0c0e12  mov r5,r9
0c0e14  add r9,#0x1
0c0e16  movb [r5],RL4
0c0e18  mov r4,r9
0c0e1a  add r9,#0x1
0c0e1c  movb [r4],[r0]
0c0e1e  mov r12,[r0+#0xe]
0c0e22  movb RL4,[r0+#0x10]
0c0e26  movbz r13,RL4
0c0e28  calls 0x0bd840
0c0e2c  mov [r0],[r4]
0c0e2e  movb RL4,[r0+#0x1]
0c0e32  mov r5,r9
0c0e34  add r9,#0x1
0c0e36  movb [r5],RL4
0c0e38  mov r4,r9
0c0e3a  add r9,#0x1
0c0e3c  movb [r4],[r0]
0c0e3e  jmpr cc_UC,0x0c0e9e
0c0e40  LAB_0c0e40: mov r12,[r0+#0xa]
0c0e44  movb RL4,[r0+#0x10]
0c0e48  movbz r13,RL4
0c0e4a  calls 0x0bd840
0c0e4e  mov [r0],[r4]
0c0e50  movb RL4,#0x0
0c0e52  mov r5,r9
0c0e54  add r9,#0x1
0c0e56  movb [r5],RL4
0c0e58  movb RL4,[r0]
0c0e5a  mov r5,r9
0c0e5c  add r9,#0x1
0c0e5e  movb [r5],RL4
0c0e60  mov r12,[r0+#0xe]
0c0e64  movb RL4,[r0+#0x10]
0c0e68  movbz r13,RL4
0c0e6a  calls 0x0bd840
0c0e6e  mov [r0],[r4]
0c0e70  movb RL4,#0x0
0c0e72  mov r5,r9
0c0e74  add r9,#0x1
0c0e76  movb [r5],RL4
0c0e78  movb RL4,[r0]
0c0e7a  mov r5,r9
0c0e7c  add r9,#0x1
0c0e7e  movb [r5],RL4
0c0e80  jmpr cc_UC,0x0c0e9e
0c0e82  LAB_0c0e82: movb RL4,#0xff
0c0e86  mov r5,r9
0c0e88  add r9,#0x1
0c0e8a  movb [r5],RL4
0c0e8c  mov r5,r9
0c0e8e  add r9,#0x1
0c0e90  movb [r5],RL4
0c0e92  mov r5,r9
0c0e94  add r9,#0x1
0c0e96  movb [r5],RL4
0c0e98  mov r5,r9
0c0e9a  add r9,#0x1
0c0e9c  movb [r5],RL4
0c0e9e  LAB_0c0e9e: movb RL4,[r8]
0c0ea0  addb RL4,#0x6
0c0ea2  movb [r8],RL4
0c0ea4  jmpr cc_UC,0x0c0efa
0c0ea6  LAB_0c0ea6: movb RL4,#0xff
0c0eaa  mov r5,r9
0c0eac  add r9,#0x1
0c0eae  movb [r5],RL4
0c0eb0  mov r5,r9
0c0eb2  add r9,#0x1
0c0eb4  movb [r5],RL4
0c0eb6  mov r5,r9
0c0eb8  add r9,#0x1
0c0eba  movb [r5],RL4
0c0ebc  mov r5,r9
0c0ebe  add r9,#0x1
0c0ec0  movb [r5],RL4
0c0ec2  mov r5,r9
0c0ec4  add r9,#0x1
0c0ec6  movb [r5],RL4
0c0ec8  movb RL4,[r8]
0c0eca  addb RL4,#0x6
0c0ecc  movb [r8],RL4
0c0ece  jmpr cc_UC,0x0c0efa
0c0ed0  LAB_0c0ed0: movb RL4,[r0+#0x8]
0c0ed4  mov r5,r9
0c0ed6  add r9,#0x1
0c0ed8  movb [r5],RL4
0c0eda  movb RL4,#0x0
0c0edc  mov r5,r9
0c0ede  add r9,#0x1
0c0ee0  movb [r5],RL4
0c0ee2  mov r5,r9
0c0ee4  add r9,#0x1
0c0ee6  movb [r5],RL4
0c0ee8  mov r5,r9
0c0eea  add r9,#0x1
0c0eec  movb [r5],RL4
0c0eee  mov r5,r9
0c0ef0  add r9,#0x1
0c0ef2  movb [r5],RL4
0c0ef4  movb RL4,[r8]
0c0ef6  addb RL4,#0x6
0c0ef8  movb [r8],RL4
0c0efa  LAB_0c0efa: add r0,#0x2
0c0efc  mov r6,[r0+]
0c0efe  mov r8,[r0+]
0c0f00  mov r9,[r0+]
0c0f02  rets
*/
