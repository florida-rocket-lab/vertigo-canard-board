Import("env")

import time
import os


def wait_for_usb(source, target, env):
    port = env.GetProjectOption("test_port")
    timeout = 10.0
    start = time.monotonic()

    print(f"Waiting for USB device: {port}")

    while not os.path.exists(port):
        if time.monotonic() - start >= timeout:
            raise RuntimeError(f"USB device not found: {port}")

        time.sleep(0.1)

    time.sleep(0.5)

    print("USB device ready.")


env.AddPostAction("upload", wait_for_usb)