import asyncio
import websockets

async def main():
    async with websockets.connect("ws://192.168.0.236:8080") as ws:
        while True:
            msg = input('Enter a message: ')          
            if msg == 'quit':        
                ws.close()
                break
            await ws.send(msg)
            result =  await ws.recv()
            print('> ', result)
asyncio.run(main())