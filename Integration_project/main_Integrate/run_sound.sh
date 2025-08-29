#!/bin/bash
sqlite3 /home/yo/test_integrated_sound.db  <<EOF
SELECT * FROM data_table;
.quit;
EOF
