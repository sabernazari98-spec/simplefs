savedcmd_/home/saber/simplefs/simplefs.mod := printf '%s\n'   simplefs.o | awk '!x[$$0]++ { print("/home/saber/simplefs/"$$0) }' > /home/saber/simplefs/simplefs.mod
