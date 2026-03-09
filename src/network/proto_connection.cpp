#include "network/proto_connection.h"
#include "core/logger.h"

namespace mmo {

ProtoConnection::ProtoConnection(asio::io_context& io_context)
    : io_context_(io_context),
      socket_(io_context),
      read_buffer_(MessageCodec::HEADER_SIZE) {
}

ProtoConnection::~ProtoConnection() {
    Close();
}

asio::ip::tcp::socket& ProtoConnection::GetSocket() {
    return socket_;
}

void ProtoConnection::Start() {
    connected_ = true;
    DoReadHeader();
}

void ProtoConnection::Close() {
    if (connected_) {
        connected_ = false;
        asio::post(io_context_, [this]() {
            asio::error_code ec;
            socket_.close(ec);
        });
    }
}

bool ProtoConnection::IsConnected() const {
    return connected_;
}

bool ProtoConnection::SendRawMessage(MessageType type, const std::string& payload) {
    if (!connected_) {
        return false;
    }

    auto buffer = codec_.EncodeMessage(type, payload);

    asio::post(io_context_, [this, buffer]() {
        bool write_in_progress = !write_queue_.empty();
        write_queue_.push_back(buffer);
        if (!write_in_progress) {
            DoWrite();
        }
    });

    return true;
}

void ProtoConnection::SetMessageHandler(MessageHandler handler) {
    message_handler_ = std::move(handler);
}

void ProtoConnection::DoReadHeader() {
    auto self = shared_from_this();
    asio::async_read(socket_, asio::buffer(read_buffer_),
        [this, self](const asio::error_code& error, std::size_t bytes_transferred) {
            if (!error && bytes_transferred == MessageCodec::HEADER_SIZE) {
                DoReadBody();
            } else {
                if (error != asio::error::eof) {
                    LOG_ERROR("Read header error: %s", error.message().c_str());
                }
                Close();
            }
        });
}

void ProtoConnection::DoReadBody() {
    uint32_t body_size = codec_.DecodeHeader(read_buffer_);
    read_buffer_.resize(MessageCodec::HEADER_SIZE + body_size);

    auto self = shared_from_this();
    asio::async_read(socket_, asio::buffer(read_buffer_.data() + MessageCodec::HEADER_SIZE, body_size),
        [this, self, body_size](const asio::error_code& error, std::size_t bytes_transferred) {
            if (!error && bytes_transferred == body_size) {
                // Decode message
                MessageType type;
                std::string payload;
                if (codec_.DecodeMessage(read_buffer_, type, payload)) {
                    // Call callback to handle message
                    if (message_handler_) {
                        message_handler_(type, payload);
                    }
                }

                // Continue reading next message
                read_buffer_.resize(MessageCodec::HEADER_SIZE);
                DoReadHeader();
            } else {
                if (error != asio::error::eof) {
                    LOG_ERROR("Read body error: %s", error.message().c_str());
                }
                Close();
            }
        });
}

void ProtoConnection::DoWrite() {
    auto self = shared_from_this();
    asio::async_write(socket_, asio::buffer(write_queue_.front()),
        [this, self](const asio::error_code& error, std::size_t bytes_transferred) {
            if (!error) {
                write_queue_.erase(write_queue_.begin());
                if (!write_queue_.empty()) {
                    DoWrite();
                } else {
                    writing_ = false;
                }
            } else {
                LOG_ERROR("Write error: %s", error.message().c_str());
                Close();
            }
        });
}

} // namespace mmo
