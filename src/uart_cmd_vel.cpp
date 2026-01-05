#include <fcntl.h>
#include <cerrno>
#include <termios.h>
#include <unistd.h>
#include <cstring>
#include <iostream>

#define SERIAL_PORT "/dev/serial0"

int open_serial_port(const char *port_name)
{
  int fd = open(port_name, O_RDWR | O_NOCTTY | O_NDELAY);
  if (fd < 0)
  {
    std::cerr << "Error opening serial port " << port_name << ": " << strerror(errno) << std::endl;
    return -1;
  }

  termios options;
  if (tcgetattr(fd, &options) != 0) {
    std::cerr << "Erreur tcgetattr" << std::endl;
    return -1;
  }

  cfsetispeed(&options, B115200);
  cfsetospeed(&options, B115200);

  options.c_cflag |= (CLOCAL | CREAD);
  options.c_cflag &= ~PARENB;
  options.c_cflag &= ~CSTOPB;
  options.c_cflag &= ~CSIZE;
  options.c_cflag |= CS8;

  options.c_lflag &= ~(ICANON | ECHO | ECHOE | ECHONL | ISIG);
  options.c_iflag &= ~(IXON | IXOFF | IXANY);
  options.c_iflag &= ~(IGNBRK|BRKINT|PARMRK|ISTRIP|INLCR|IGNCR|ICRNL);
  options.c_oflag &= ~(OPOST | ONLCR);

  tcsetattr(fd, TCSANOW, &options);

  std::cout << "Serial port " << port_name << " opened successfully." << std::endl;
  return fd;
}

int main(int argc, char ** argv)
{
  (void) argc;
  (void) argv;

  const int fd = open_serial_port(SERIAL_PORT);
  if (fd < 0)
  {
    std::cerr << "Failed to open serial port." << strerror(errno) << std::endl;
    return 1;
  }

  std::cout << "Hello, UART_CMD_VEL Node!" << std::endl;

  unsigned char cmd[] = "Hello";
  int bytes_written = write(fd, cmd, sizeof(cmd) - 1); // -1 pour ne pas envoyer le \0 final

  if (bytes_written < 0) {
    std::cerr << "Writing error." << strerror(errno) << std::endl;
  }

  close(fd);
  return 0;
}
