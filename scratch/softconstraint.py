import time

velocity = 0.0
position = 10.0
lmbda = 0.0

baumgarte = 0.1
gamma = 0.5

dt = 1/60
while True:

    lmbda = (-velocity - baumgarte / dt * position) / (1 + gamma / dt)
    velocity += lmbda
    position += dt * velocity
    
    print(f"\r{position}", end="")
    
    time.sleep(0.01)