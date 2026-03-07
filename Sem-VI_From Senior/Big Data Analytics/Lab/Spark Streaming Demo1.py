# Databricks notebook source
from pyspark.sql import SparkSession
from pyspark.sql.types import StructType, StringType, IntegerType

schema = StructType() \
    .add("File", StringType(), True) \
    .add("Shop", StringType(), True) \
    .add("Sale_count", IntegerType(), True)


# COMMAND ----------

# Create directories in DBFS
dbutils.fs.mkdirs("/FileStore/tables/stream_read")
dbutils.fs.mkdirs("/FileStore/tables/stream_write")
dbutils.fs.mkdirs("/FileStore/tables/stream_checkpoint")

#dbutils.fs.rm("/FileStore/tables/stream_read",True)
#dbutils.fs.rm("/FileStore/tables/stream_write",True)
#dbutils.fs.rm("/FileStore/tables/stream_checkpoint",True)


# COMMAND ----------

df = spark.readStream.format("csv").schema(schema).option("header",True).option("sep",",").load("/FileStore/tables/stream_read/")
aggregated_df = df.groupBy("Shop").sum("Sale_count")
display(aggregated_df)

# COMMAND ----------

df_write = df.writeStream.format("parquet").outputMode("append").option("path", "/FileStore/tables/stream_write/").option("checkpointLocation","/FileStore/tables/stream_checkpoint").start().awaitTermination()

# COMMAND ----------

display(spark.read.format("parquet").load("/FileStore/tables/stream_write/*.parquet"))

# COMMAND ----------

import socket
s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
try:
    s.connect(("127.0.0.1", 9999))
    print("Connection successful!")
except Exception as e:
    print(f"Connection failed: {e}")
s.close()

# COMMAND ----------



# COMMAND ----------

from pyspark.sql.types import StringType
from pyspark.sql.functions import split, explode

# Read stream from socket
socket_df = (spark.readStream
                 .format("socket")
                 .option("host", "127.0.0.1")  # Replace with actual host
                 .option("port", 9999)
                 .load())

# Convert binary data to string
socket_df = socket_df.selectExpr("CAST(value AS STRING)")
words_df = socket_df.select(explode(split(socket_df.value, " ")).alias("word"))

# Count occurrences of each word
word_count_df = words_df.groupBy("word").count()

# Display the streaming data
display(word_count_df)
#display(socket_df)


# COMMAND ----------

query = word_count_df \
    .writeStream \
    .outputMode("complete") \
    .format("console") \
    .trigger(processingTime="2 seconds")\
    .start()
query.awaitTermination()

# COMMAND ----------


