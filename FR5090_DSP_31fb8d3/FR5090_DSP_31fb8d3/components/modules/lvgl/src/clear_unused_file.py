import os

for home, dirs, files in os.walk('.'):
    for file in files:
        if os.path.splitext(file)[-1] == '.c':
            os.remove(home+'\\'+file)
            #print(home+file)
    
