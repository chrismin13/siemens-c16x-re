# Render cal_variants.py "map" output for u16 0..65535 maps as rounded percent
{ if ($1=="##") print; else { printf "%6s", $1; for(i=2;i<=NF;i++) printf " %3d", $i*100/65535+0.5; print "" } }
