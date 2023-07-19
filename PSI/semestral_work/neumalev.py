"""Semestral work PSI
   Goal: Implement client-server communication: directing bots to the target
   Author: neumalev
   Version: 1.0 """

# library imports
import socket
import socketserver
import time
import re
from threading import Thread

# id table = {key: Key ID, value: list of Server Key and Client Key}
KEY_ID = {0: [23019, 32037],
          1: [32037, 29295],
          2: [18789, 13603],
          3: [16443, 29533],
          4: [18189, 21952]}

# constants
TIMEOUT = 1
TIMEOUT_RECHARGING = 5

PORT_MAIN = 3999
END_SEQ = "\a\b"

# server responses
SERVER_MOVE = "102 MOVE" + END_SEQ
SERVER_TURN_LEFT = "103 TURN LEFT" + END_SEQ
SERVER_TURN_RIGHT = "104 TURN RIGHT" + END_SEQ
SERVER_PICK_UP = "105 GET MESSAGE" + END_SEQ
SERVER_LOGOUT = "106 LOGOUT" + END_SEQ
SERVER_KEY_REQUEST = "107 KEY REQUEST" + END_SEQ
SERVER_OK = "200 OK" + END_SEQ
SERVER_LOGIN_FAILED = "300 LOGIN FAILED" + END_SEQ
SERVER_SYNTAX_ERROR = "301 SYNTAX ERROR" + END_SEQ
SERVER_LOGIC_ERROR = "302 LOGIC ERROR" + END_SEQ
SERVER_KEY_OUT_OF_RANGE_ERROR = "303 KEY OUT OF RANGE" + END_SEQ

class ClientThread(Thread):
    """A class for communication with the client in a thread.
       The class receives or sends messages to the client and
       it also contains the logic of moving for the robots."""
    def __init__(self, client_socket):
        """Thread initialization"""
        Thread.__init__(self)
        self.client_socket = client_socket
        self.client_username = ""
        self.thread_running = True

        # robot location
        self.prev_loc = ()
        self.curr_loc = ()

    def recv(self, username_check=False, secret_check=False, client_ok=False, confirmation_check=False) -> str:
        """A method for receiving client messages byte by byte.
           Check if the message exceeds the permited length.
           Check the recharging messages."""
        message = ""
        while END_SEQ != message[-2:]:
            byte = self.client_socket.recv(1)
            message += byte.decode("ascii")
            if username_check and len(message) == 20 and END_SEQ != message[-2:]:
                self.send(SERVER_SYNTAX_ERROR)
                self.end()
                raise Exception("Max length of username exceeded")
            if secret_check and len(message) == 100 and END_SEQ != message[-2:]:
                self.send(SERVER_SYNTAX_ERROR)
                self.end()
                raise Exception("Max length of secret exceeded")
            if client_ok and len(message) == 12 and END_SEQ != message[-2:]:
                self.send(SERVER_SYNTAX_ERROR)
                self.end()
                raise Exception("Max length of client_ok exceeded")
            if confirmation_check and len(message) == 7 and END_SEQ != message[-2:]:
                self.send(SERVER_SYNTAX_ERROR)
                self.end()
                raise Exception("Max length of confirmation exceeded")

        # recharching
        if message == "RECHARGING\a\b":
            self.client_socket.settimeout(TIMEOUT_RECHARGING)
            message = ""
            while END_SEQ != message[-2:]:
                byte = self.client_socket.recv(1)
                message += byte.decode("ascii")
            self.client_socket.settimeout(TIMEOUT)
            if message != "FULL POWER\a\b":
                self.send(SERVER_LOGIC_ERROR)
                self.end()
                raise Exception("Not having full power message after recharging")
            message = self.recv() + END_SEQ

        # rm END_SEQ
        return message[:-2]

    def send(self, message: str) -> None:
        """A method for sending client messages."""
        self.client_socket.sendall(message.encode())
        # print("Sending a message:", message)

    def end(self) -> None:
        """A method for terminating the connection
           with the client and the server"""
        self.client_socket.close()
        self.thread_running = False
        print("Terminating the connection with the client!")

    def usr_hashf(self, username: str) -> int:
        """A method for creating a hash from the client username"""
        result = 0
        for char in username:
            result += ord(char)
        return (result * 1000) % 65536

    def loc_convert(self, str_loc: str) -> tuple:
        """A method for converting string location to tuple.
           Taken from https://stackoverflow.com/questions/42751063/python-filter-positive-and-negative-integers-from-string?fbclid=IwAR1aQ_7JIGFTFjN553ad1oM4WQuvEhPNMpjHzfSx3DE8Kb5uFl7AlAek-Pk"""
        loc_list = [int(d) for d in re.findall(r'-?\d+', str_loc)]
        return tuple(loc_list)

    def authentification(self):
        """A method for verifying the client and then setting up the connection."""
        # receive a username
        self.client_username = self.recv(username_check=True)
        if len(self.client_username) > 18:
            self.send(SERVER_SYNTAX_ERROR)
            self.end()
            return
        self.send(SERVER_KEY_REQUEST)

        # receive client_key_id
        key_id = self.recv()
        if not key_id.isnumeric():
            self.send(SERVER_SYNTAX_ERROR)
            self.end()
            return
        key_id = int(key_id)

        # key id out of range
        if not 0 <= key_id <= 4:
            self.send(SERVER_KEY_OUT_OF_RANGE_ERROR)
            self.end()
            return
        usr_hash = self.usr_hashf(self.client_username)
        server_code = (usr_hash + KEY_ID[key_id][0]) % 65536
        self.send(f"{server_code}\a\b")

        # receive and check client confirmation
        client_code = self.recv()
        if len(client_code) > 5 or " " in client_code:
            self.send(SERVER_SYNTAX_ERROR)
            self.end()
            return
        client_code = int(client_code)
        client_hash = (client_code - KEY_ID[key_id][1]) % 65536

        # check if we are talking with the same client
        if usr_hash == client_hash:
            self.send(SERVER_OK)
            self.prev_loc = self.loc_convert(self.action(SERVER_MOVE, client_ok=True))
        else:
            self.send(SERVER_LOGIN_FAILED)
            self.end()

    def action(self, cmd: str, secret_check=False, client_ok=False) -> str:
        """A method that combines sending and receiving message.
           Check if the movement confirmation is not a float or has too much spaces."""
        self.send(cmd)
        message = self.recv(secret_check=secret_check, client_ok=client_ok)

        # floating point or too much spaces
        if cmd in [SERVER_MOVE, SERVER_TURN_LEFT, SERVER_TURN_RIGHT]:
            if "." in message or message.count(" ") != 2:
                self.send(SERVER_SYNTAX_ERROR)
                self.end()
        return message

    def target_found(self) -> None:
        """A method for picking up the secret and logging out."""
        self.action(SERVER_PICK_UP, secret_check=True)
        self.action(SERVER_LOGOUT)
        self.end()

    def direction_to_y_0(self) -> None:
        """A method for directing client to the y=0 line
           while being on the x=0 line.
           Directions:
            ( 1, 0) RIGHT
            (-1, 0) LEFT
            ( 0, 1) UP
            ( 0,-1) DOWN"""
        direction = tuple(map(lambda i, j: i - j, self.curr_loc, self.prev_loc))
        if self.curr_loc[1] == 0:
            self.target_found()

        # above the y=0 line
        elif self.curr_loc[1] > 0:
            if direction == (0,-1):
                return
            if direction == (0,1):
                self.action(SERVER_TURN_LEFT,  client_ok=True)
                self.action(SERVER_TURN_LEFT,  client_ok=True)
            elif direction == (1,0):
                self.action(SERVER_TURN_RIGHT, client_ok=True)
            elif direction == (-1, 0):
                self.action(SERVER_TURN_LEFT, client_ok=True)
        # below the y=0 line
        else:
            if direction == (0,1):
                return
            if direction == (0,-1):
                self.action(SERVER_TURN_LEFT, client_ok=True)
                self.action(SERVER_TURN_LEFT, client_ok=True)
            elif direction == (1,0):
                self.action(SERVER_TURN_LEFT, client_ok=True)
            elif direction == (-1,0):
                self.action(SERVER_TURN_RIGHT, client_ok=True)

    def direction_to_x_0(self) -> None:
        """A method for directing the client to the x=0 line.
           Directions:
            ( 1, 0) RIGHT
            (-1, 0) LEFT
            ( 0, 1) UP
            ( 0,-1) DOWN"""
        self.curr_loc = self.loc_convert(self.action(SERVER_MOVE, client_ok=True))

        # robot bumped into an obstacle
        if self.prev_loc == self.curr_loc:
            self.action(SERVER_TURN_LEFT, client_ok=True)
            self.curr_loc = self.loc_convert(self.action(SERVER_MOVE, client_ok=True))

        # substract two tuples
        # https://www.geeksforgeeks.org/python-addition-of-tuples/
        direction = tuple(map(lambda i, j: i - j, self.curr_loc, self.prev_loc))

        # right away from the x=0 line
        if self.curr_loc[0] > 0:
            if direction == (1,0):
                self.action(SERVER_TURN_LEFT, client_ok=True)
                self.action(SERVER_TURN_LEFT, client_ok=True)
            elif direction == (0,1):
                self.action(SERVER_TURN_LEFT, client_ok=True)
            elif direction == (0,-1):
                self.action(SERVER_TURN_RIGHT, client_ok=True)
        # left away from the x=0 line
        elif self.curr_loc[0] < 0:
            if direction == (-1,0):
                self.action(SERVER_TURN_LEFT, client_ok=True)
                self.action(SERVER_TURN_LEFT, client_ok=True)
            elif direction == (0,1):
                self.action(SERVER_TURN_RIGHT, client_ok=True)
            elif direction == (0,-1):
                self.action(SERVER_TURN_LEFT, client_ok=True)

    def obstacle(self) -> None:
        """A method for passing the obstacles."""
        self.action(SERVER_TURN_LEFT, client_ok=True)
        self.prev_loc = self.loc_convert(self.action(SERVER_MOVE, client_ok=True))
        self.action(SERVER_TURN_RIGHT, client_ok=True)
        self.curr_loc = self.loc_convert(self.action(SERVER_MOVE, client_ok=True))

        # not on the x=0 line
        if self.curr_loc[0] != 0:
            self.prev_loc = self.curr_loc
            self.curr_loc = self.loc_convert(self.action(SERVER_MOVE, client_ok=True))
            if self.curr_loc[0] != 0:
                self.prev_loc = self.curr_loc
                self.action(SERVER_TURN_RIGHT, client_ok=True)
                self.curr_loc = self.loc_convert(self.action(SERVER_MOVE, client_ok=True))
                if self.curr_loc[0] != 0:
                    self.loc_convert(self.action(SERVER_TURN_LEFT, client_ok=True))

    def movement(self) -> None:
        """A method for moving the client to the target."""
        # on the x=0 line
        if self.curr_loc[0] == 0:
            self.direction_to_y_0()

        self.prev_loc = self.curr_loc
        self.curr_loc = self.loc_convert(self.action(SERVER_MOVE, client_ok=True))

        # bumped into an obstacle
        if self.prev_loc == self.curr_loc:
            self.obstacle()

        if self.curr_loc == (0,0):
            self.target_found()

    def run(self) -> None:
        """This method runs the communication. Called by the class Thread"""
        # set how long the server wait for the response (in sec)
        self.client_socket.settimeout(1)
        try:
            # authentification
            self.authentification()
            # movement
            self.direction_to_x_0()
            while self.thread_running:
                self.movement()
        except socketserver.socket.timeout as err:
            self.end()
            print("The client didn't answer for a long time, so he got kicked\n\n", err)
        finally:
            self.client_socket.close()

# This part of the program starts individual threads.
# Each thread is having fun with just one client.
MAIN_THREAD_RUNNING = True
if __name__ == "__main__":
    # set up socket communication
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    server.bind(("localhost", 3999))
    thrs = []

    print("Time:", time.ctime())
    print("The server is running! Now run the tester from the terminal with the command:\n\n",\
          '\033[1m', "./tester 3999 localhost\n")

    # create a new thread for each client
    while MAIN_THREAD_RUNNING:
        server.listen(4)
        client, ip_add = server.accept()
        new_thread = ClientThread(client)
        new_thread.start()
        thrs.append(new_thread)

    # After the main while loop ends, all threads should join back to the program
    for t in thrs:
        t.join()
