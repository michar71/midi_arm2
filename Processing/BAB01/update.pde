import java.io.FileInputStream;
import java.io.IOException;

//Updatefile info
class updatefile
{
 long update_size = 0;
 int update_position = 0;
 int lastBytesRead = 0;
 int totalBytesRead = 0;
 int min_ver_file = 0;
 int maj_ver_file = 0;
 String binary_file;
}

//Deal with update files
class update
{

 File f = null;
 FileInputStream fis = null;
 
 
 public boolean loadUpdateInfo(updatefile uf)
 {
  //Open JSON file
  JSONArray values;
  String filename = "update.json";
  
  //Check if file exists
  File f = dataFile(filename);
  boolean exist = f.isFile();
  if (exist == false)
  {
      println("Update Description JSON file does not exist");
      return false;
  }
  f = null;
  
  //Load data from file  
  try
  {
   values = loadJSONArray(filename);
    for (int i = 0; i < values.size(); i++) 
    {   
  
        JSONObject setting = values.getJSONObject(i); 
        uf.binary_file = setting.getString("UpgradeFile","");
        uf.maj_ver_file = setting.getInt("MajorVersion",-1);
        uf.min_ver_file = setting.getInt("MinorVersion",-1);
        
      
      if ((uf.maj_ver_file == -1) || (uf.min_ver_file == -1))
      {
        println("No FW Version defined in JSON file.");
        return false;   
      } 
      if (uf.binary_file.equals(""))
      {
        println("No FW update file defined in JSON file.");
        return false;
      }
    }
  }
  catch (Exception e)
  {
    println("Error reading binary file: " + e.getMessage());
    e.printStackTrace();
    return false;
  }
  
  //See if binary exists
  boolean res =checkForUpdateBinary(uf);
  if (res == false)
  {
    println("Update file error");
    return false;
  }
  else
  {
    println("Update File found");
    return true;
  }
 }
 
 
 //Open file
 //Get filesize
 //Get a handle on file
public boolean checkForUpdateBinary(updatefile uf)
{
  //Check if file exists
  println("Checking for update binary");
  f = dataFile(uf.binary_file);
  boolean exist = f.isFile();
  if (exist == false)
  {
      println("Update file does not exist.");
      return false;
  }
  
  //Check filesize
  uf.update_size = f.length();
  if (uf.update_size == 0)
  {
    println("binary size is zero");
    return false;
  }
  uf.update_position = 0;
   println("Binary size = "+uf.update_size);
  
  try 
  {
    String filen = dataPath(uf.binary_file);
    println("Binary file is: " + filen);
    fis = new FileInputStream(filen);
    println("update filestream ready");
    return true;
  }
  catch (IOException e) 
  {
        println("Error reading binary file: " + e.getMessage()); //<>//
        e.printStackTrace();
        return false;
  }
}
 

 
 public byte[] getUpgradeBinaryChunk(updatefile uf,int size)
 {
    byte[] buffer = new byte[size];
    try
    {
      if (fis == null)
      {
        println("File Handle is null...");
        return null;
      }
      uf.lastBytesRead = fis.read(buffer);
      if (uf.lastBytesRead != -1)
      {
        uf.totalBytesRead = uf.totalBytesRead + uf.lastBytesRead;
        return buffer;
      }        
      else
      {
        return null;
      }
    }
    catch (IOException e) 
    {
      println("Error reading binary file: " + e.getMessage());
      e.printStackTrace();
      return null;
    }
 }

boolean validateUpdate(updatefile uf,int maj_ver,int min_ver)
{
  int hardwareVer = maj_ver * 100 + min_ver;
  int fileVer = uf.maj_ver_file * 100 + uf.min_ver_file;
  
  if (fileVer > hardwareVer)
    return true;
  else
    return false;
}
 
 public String turnUpgradeChunkToASCII(byte[] buffer,int size)
 {
   String newstr ="";
  
   
   for (int b=0;b<size;b++)
   {
     newstr= newstr + hex(buffer[b],2);
   }
   
   return newstr;
 }


  public byte calcchecksum(byte[] buffer)
  {
    byte cs = 0;
    
     for (int b=0;b<buffer.length;b++)
     {
       cs ^= buffer[b];
     }
     return cs;
  }
}
