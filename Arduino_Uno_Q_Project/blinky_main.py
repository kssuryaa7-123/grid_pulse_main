from arduino.app_utils import *
import time

def loop():
    # Keep the python application container alive without calling non-existent hardware methods
    time.sleep(5)

App.run(user_loop=loop)
