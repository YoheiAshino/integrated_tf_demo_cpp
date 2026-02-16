#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point_stamped.hpp"

class LoggerNode : public rclcpp::Node {
public:
  LoggerNode() : Node("logger_node") {
    sub_ = create_subscription<geometry_msgs::msg::PointStamped>(
      "/sensor/point_map", 10,
      [this](geometry_msgs::msg::PointStamped::SharedPtr msg) {
        RCLCPP_INFO(get_logger(), "point_map: (%.2f, %.2f, %.2f)",
          msg->point.x, msg->point.y, msg->point.z);
      });
  }

private:
  rclcpp::Subscription<geometry_msgs::msg::PointStamped>::SharedPtr sub_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<LoggerNode>());
  rclcpp::shutdown();
  return 0;
}
