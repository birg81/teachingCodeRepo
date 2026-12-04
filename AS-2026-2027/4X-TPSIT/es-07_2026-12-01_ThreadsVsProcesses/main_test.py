from multiprocessing import Process
from threading import Thread
from time import time

def heavy_calculation():
	total = 0
	for i in range(50_000_000):
		total += i

if __name__ == '__main__':
	# 2. Test con i Processi
	start_time = time()
	p1 = Process(target = heavy_calculation)
	p2 = Process(target = heavy_calculation)

	p1.start()
	p2.start()
	p1.join()
	p2.join()
	process_time = time() - start_time

	# Thread
	start_time = time()
	t1 = Thread(target = heavy_calculation)
	t2 = Thread(target = heavy_calculation)

	t1.start()
	t2.start()
	t1.join()
	t2.join()
	thread_time = time() - start_time


	print(
f'''
Processes: {process_time:.4f} sec.
Threads: {thread_time:.4f} sec.
ratio time: {process_time / thread_time :.2f}
''')
