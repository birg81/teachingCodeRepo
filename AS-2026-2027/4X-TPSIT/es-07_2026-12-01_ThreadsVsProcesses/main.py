from os import getpid
from time import sleep
from threading import Thread

def task(name: str = 'fruit'):
	for i in range(20):
		print(f"{name}: {i}")
		sleep(1)
	print(f'{name} has finished!')

if __name__ == '__main__':
	t1 = Thread(target= task, args= ('papaya',))		# 🥭
	t2 = Thread(target= task, args= ('durian',))		# 🍈
	t3 = Thread(target= task, args= ('pomelo',))		# 🍊

	t1.start()
	t2.start()
	t3.start()

	print(
f'''
PID: {getpid()}\tNAME: {t1.name}\tTID: {t1.ident}\tNative: {t1.native_id}
PID: {getpid()}\tNAME: {t2.name}\tTID: {t2.ident}\tNative: {t2.native_id}
PID: {getpid()}\tNAME: {t3.name}\tTID: {t3.ident}\tNative: {t3.native_id}
'''
	)

	# Wait for all threads to finish
	#t1.join()
	#t2.join()
	#t3.join()
