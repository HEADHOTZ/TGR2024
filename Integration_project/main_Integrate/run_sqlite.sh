#!/bin/bash
sqlite3 /home/yo/Integration_project/main_Integrate/test_integrated_mqtt.db <<EOF
SELECT * FROM data_table;
.quit;
EOF
