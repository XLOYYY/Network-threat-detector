#pragma once

#include <string>
#include <string_view>
#include <cstdint>
#include <utility>


class httpRequestEvent {

public:

    httpRequestEvent(std::string ip_addr, std::string http_method, std::string uri, std::string host,
                         std::string user_agent, std::string accept, std::string content_type,
                         size_t content_length = 0, std::string body = {}, uint64_t timestamp = 0)

                :   ip_addr(std::move(ip_addr)),
                    http_method(std::move(http_method)),
                    uri(std::move(uri)),
                    host(std::move(host)),
                    user_agent(std::move(user_agent)),
                    accept(std::move(accept)),
                    content_type(std::move(content_type)),
                    content_length(content_length),
                    body(std::move(body)),
                    timestamp(timestamp)
                    {}

    ~httpRequestEvent() = default;

    const std::string& getAddr() const {
        return ip_addr;
    }

    const std::string& getHttpMethod() const {
        return http_method;
    }

    std::string_view getUri() const {
        return uri;
    }
    
    const std::string& getHost() const {
        return host;
    }

    const std::string& getUserAgent() const {
        return user_agent;
    }

    const std::string& getAccept() const {
        return accept;
    }

    const std::string& getContentType() const {
        return content_type;
    }

    size_t getLength() const {
        return content_length;
    }

    std::string_view getBody() const {
        return body;
    }

    uint64_t getTime() const {
        return timestamp;
    }

    

    private:
    
    std::string ip_addr;
    std::string http_method;
    std::string uri;
    std::string host;

    std::string user_agent;
    std::string accept;
    std::string content_type;
    size_t content_length;
    std::string body;
    uint64_t timestamp;



};

class httpResponseEvent {


    public:

    httpResponseEvent(std::string status , std::string server, std::string content_type, size_t content_length, std::string body = {}, uint64_t timestamp = 0)
    :   status(std::move(status)),
        server(std::move(server)), 
        content_type(std::move(content_type)), 
        content_length(content_length), 
        body(std::move(body)), 
        timestamp(timestamp)
    {}

    ~httpResponseEvent() = default;

    const std::string& getStatus() const {
        return status;
    }

    const std::string& getServer() const {
        return server;
    }

    const std::string& getContentType() const {
        return content_type;
    }

    size_t getContentLength() const {
        return content_length;
    }
    
    std::string_view getBody() const {
        return body;
    }

    uint64_t getTime() const {
        return timestamp;
    } 

    private:
    
    std::string status;
    std::string server;
    std::string content_type;
    size_t content_length;
    std::string body;
    uint64_t timestamp;

};


