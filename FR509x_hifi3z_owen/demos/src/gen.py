f_in = open('codec.s', 'r')
f_out = open('codec_split.s', 'w')

counter = 0
for line in f_in.readlines():
    f_out.write(line)
    if line.find('.align') != -1:
        f_out.write('    .section .text.codec_%d\n' % counter)
        counter = counter + 1
        
f_in.close()
f_out.close()
