#pragma once
#include "esphome/core/component.h"
#include "esphome/components/media_player/media_player.h"
#include <string>
#include <mutex>
#include <deque>
#include <vector>
#include <esp_http_server.h>
namespace esphome { namespace dlna_renderer {
class Renderer : public Component {
 public:
  void set_player(media_player::MediaPlayer *p) { player_=p; }
  void loop() override;
  void observe_log(const char *message);
  void set_radio_context(const std::string &url, const std::string &name);
  void dump_config() override;
  void update_metadata(bool sendspin_active, bool http_active, const std::string &artist, const std::string &title);
 private:
  struct Track { std::string url,title,artist,album,art; };
  std::vector<Track> tracks_;
  int track_index_=-1;
  std::string radio_art_;
  void clear_tracks_locked(){tracks_.clear();track_index_=-1;}
  struct Command { std::string action, value; };
  media_player::MediaPlayer *player_{};
  int udp_=-1;
  httpd_handle_t http_=nullptr;
  std::string ip_, uuid_, uri_;
  std::mutex mutex_;
  std::deque<Command> queue_;
  int volume_=50;
  bool muted_=false;
  bool ss_active_=false, http_active_=false, icy_running_=false;
  uint32_t icy_at_=0, radio_generation_=0;
  std::string radio_stream_, radio_name_, icy_title_, ss_artist_, ss_title_;
  static void icy_worker(void *arg);
  void clear_radio_locked();
  std::string state_="STOPPED";
  uint32_t retry_=0, announce_=0, command_at_=0;
  bool start(const std::string &ip);
  void stop();
  void ssdp();
  static esp_err_t handle(httpd_req_t *r);
  esp_err_t request(httpd_req_t *r);
};
}}
