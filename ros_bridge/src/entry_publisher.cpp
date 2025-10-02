/*
 * Copyright (c) 2015-2016, Thomas Keh
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *    1. Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *
 *    2. Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *
 *    3. Neither the name of the copyright holder nor the names of its
 *       contributors may be used to endorse or promote products derived from
 *       this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */
 
#include "entry_publisher.h"
#include "utils.h"
#include "logger.h"
#include <rclcpp/rclcpp.hpp>
#include "sdo_error.h"

#include <std_msgs/std_msgs/msg/u_int8.hpp>
#include <std_msgs/std_msgs/msg/u_int16.hpp>
#include <std_msgs/std_msgs/msg/u_int32.hpp>
#include <std_msgs/std_msgs/msg/int8.hpp>
#include <std_msgs/std_msgs/msg/int16.hpp>
#include <std_msgs/std_msgs/msg/int32.hpp>
#include <std_msgs/std_msgs/msg/bool.hpp>
#include <std_msgs/std_msgs/msg/string.hpp>

#include <string>

namespace kaco {

EntryPublisher::EntryPublisher(rclcpp::Node::SharedPtr node, Device& device, const std::string& entry_name, const ReadAccessMethod access_method)
	: Publisher(node), m_device(device), m_entry_name(entry_name), m_access_method(access_method)
{

	uint8_t node_id = device.get_node_id();
	m_device_prefix = "device" + std::to_string(node_id) + "/";
	// no spaces and '-' allowed in ros names
	m_name = Utils::escape(entry_name);
	m_type = device.get_entry_type(entry_name);

}

void EntryPublisher::advertise() {

	std::string topic = m_device_prefix+"get_"+m_name;
	DEBUG_LOG("Advertising "<<topic);

	switch(m_type) {
		case Type::uint8:
			m_publisher_uint8 = m_node->create_publisher<std_msgs::msg::UInt8>(topic, queue_size);
			break;
		case Type::uint16:
			m_publisher_uint16 = m_node->create_publisher<std_msgs::msg::UInt16>(topic, queue_size);
			break;
		case Type::uint32:
			m_publisher_uint32 = m_node->create_publisher<std_msgs::msg::UInt32>(topic, queue_size);
			break;
		case Type::int8:
			m_publisher_int8 = m_node->create_publisher<std_msgs::msg::Int8>(topic, queue_size);
			break;
		case Type::int16:
			m_publisher_int16 = m_node->create_publisher<std_msgs::msg::Int16>(topic, queue_size);
			break;
		case Type::int32:
			m_publisher_int32 = m_node->create_publisher<std_msgs::msg::Int32>(topic, queue_size);
			break;
		case Type::boolean:
			m_publisher_bool = m_node->create_publisher<std_msgs::msg::Bool>(topic, queue_size);
			break;
		case Type::string:
			m_publisher_string = m_node->create_publisher<std_msgs::msg::String>(topic, queue_size);
			break;
		default:
			ERROR("[EntryPublisher::advertise] Invalid entry type.")
	}

	m_publish_state = true;
}

void EntryPublisher::set_publish_state(bool state) {
	m_publish_state = state;
}

void EntryPublisher::publish() {

	if (!m_publish_state) {
	    RCLCPP_WARN_STREAM_ONCE(m_node->get_logger(), "[EntryPublisher] m_publish_state is not 'true', not publishing anything (tip: call set_publish_state(true);)");
		return;
	}

	try {

		Value value = m_device.get_entry(m_entry_name, m_access_method);

		switch(m_type) {
			case Type::uint8: {
				auto msg = std_msgs::msg::UInt8();
				msg.data = value; // auto cast!
				m_publisher_uint8->publish(msg);
				break;
			}
			case Type::uint16: {
				auto msg = std_msgs::msg::UInt16();
				msg.data = value; // auto cast!
				m_publisher_uint16->publish(msg);
				break;
			}
			case Type::uint32: {
				auto msg = std_msgs::msg::UInt32();
				msg.data = value; // auto cast!
				m_publisher_uint32->publish(msg);
				break;
			}
			case Type::int8: {
				auto msg = std_msgs::msg::Int8();
				msg.data = value; // auto cast!
				m_publisher_int8->publish(msg);
				break;
			}
			case Type::int16: {
				auto msg = std_msgs::msg::Int16();
				msg.data = value; // auto cast!
				m_publisher_int16->publish(msg);
				break;
			}
			case Type::int32: {
				auto msg = std_msgs::msg::Int32();
				msg.data = value; // auto cast!
				m_publisher_int32->publish(msg);
				break;
			}
			case Type::boolean: {
				auto msg = std_msgs::msg::Bool();
				msg.data = value; // auto cast!
				m_publisher_bool->publish(msg);
				break;
			}
			case Type::string: {
				auto msg = std_msgs::msg::String();
				msg.data = (std::string) value;
				m_publisher_string->publish(msg);
				break;
			}
			default: {
				ERROR("[EntryPublisher::advertise] Invalid entry type.")
			}
		}
		
	} catch (const sdo_error& error) {
		// TODO: only catch timeouts?
		ERROR("Exception in EntryPublisher::publish(): "<<error.what());
	}

}

} // end namespace kaco