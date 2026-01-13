#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from example_interfaces.msg import Int16

class Numbercreatornode(Node):

    def __init__(self):
        self.old=0
        self.count=0
        super().__init__("number_counter")
        self.subscriber_=self.create_subscription(
            Int16,"number",self.publishnum,10)
        self.publisher=self.create_publisher(Int16,"number_count",10)
        self.get_logger().info("num_creator started")
    def publishnum(self,msg:Int16):
        if self.old==msg.data:
            self.count=self.count+1
            self.old=msg.data
            #self.get_logger().info("here")
        else:
            self.old=msg.data
        if not self.count%2:
            msg2=Int16()
            msg2.data=self.count
            self.publisher.publish(msg2)
        #self.get_logger().info(f"count={self.count}")

def main(args=None):
    rclpy.init(args=args)
    node = Numbercreatornode()
    rclpy.spin(node)
    rclpy.shutdown()
if __name__=="__main__":
    main()