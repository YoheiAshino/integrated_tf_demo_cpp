#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point_stamped.hpp"

using namespace std::chrono_literals;

class FakeSensorNode : public rclcpp::Node {
public:
  FakeSensorNode() : Node("fake_sensor_node"), t_(0.0) {
    pub_ = create_publisher<geometry_msgs::msg::PointStamped>("/sensor/point_bl", 10);
    timer_ = create_wall_timer(100ms, std::bind(&FakeSensorNode::on_timer, this));
  }

private:
  void on_timer() {
    geometry_msgs::msg::PointStamped msg;
    msg.header.stamp = this->get_clock()->now();
    msg.header.frame_id = "base_link";

    // 例：前方1mの点が少し左右に揺れる
    msg.point.x = 1.0;
    msg.point.y = 0.3 * std::sin(t_);
    msg.point.z = 0.0;
    t_ += 0.1;

    pub_->publish(msg);
  }

  double t_;
  rclcpp::Publisher<geometry_msgs::msg::PointStamped>::SharedPtr pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<FakeSensorNode>());
  rclcpp::shutdown();
  return 0;
}
