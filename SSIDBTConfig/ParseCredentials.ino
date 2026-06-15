// ===== CREDENTIAL PARSER =====
bool parseCredentials(String input, String &ssid, String &pass) {

  int nl = input.indexOf('\n');
  if (nl > 0) {
    ssid = input.substring(0, nl);
    pass = input.substring(nl + 1);
    return ssid.length() && pass.length();
  }

  int pipe = input.indexOf('|');
  if (pipe > 0) {
    ssid = input.substring(0, pipe);
    pass = input.substring(pipe + 1);
    return ssid.length() && pass.length();
  }

  int tab = input.indexOf('\t');
  if (tab > 0) {
    ssid = input.substring(0, tab);
    pass = input.substring(tab + 1);
    return ssid.length() && pass.length();
  }

  int comma = input.indexOf(',');
  if (comma > 0 && input.lastIndexOf(',') == comma) {
    ssid = input.substring(0, comma);
    pass = input.substring(comma + 1);
    return ssid.length() && pass.length();
  }

  return false;
}

