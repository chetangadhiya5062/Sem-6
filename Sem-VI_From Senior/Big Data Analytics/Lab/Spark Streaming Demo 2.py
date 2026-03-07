# Databricks notebook source
#Structured Streaming using the Python DataFrames API
#Apache Spark includes a high-level stream processing API, Structured Streaming. In this notebook we take a quick look at how to use the DataFrame API to build Structured Streaming applications. We want to compute real-time metrics like running counts and windowed counts on a stream of timestamped actions (e.g. Open, Close, etc).

#Sample Data
#We have some sample action data as files in /databricks-datasets/structured-streaming/events/ which we are going to use to build this appication. Let's take a look at the contents of this directory.
#To run this notebook, import it and attach it to a Spark cluster.

dbutils.fs.ls("/databricks-datasets/structured-streaming/events/")


# COMMAND ----------


#There are about 50 JSON files in the directory. Let's see what each JSON file contains.
dbutils.fs.head("/databricks-datasets/structured-streaming/events/file-0.json")


# COMMAND ----------

#Each line in the file contains JSON record with two fields - time and action. Let's try to analyze these files interactively.
df = spark.read.json("/databricks-datasets/structured-streaming/events/")
df.show(truncate=False)

# COMMAND ----------

#Batch/Interactive Processing
#The usual first step in attempting to process the data is to interactively query the data. Let's define a static DataFrame on the files, and give it a table name.


from pyspark.sql.types import *

# COMMAND ----------

inputPath = "/databricks-datasets/structured-streaming/events/"

# COMMAND ----------

# Since we know the data format already, let's define the schema to speed up processing (no need for Spark to infer schema)
jsonSchema = StructType([ StructField("time", TimestampType(), True), StructField("action", StringType(), True) ])

# COMMAND ----------

# Static DataFrame representing data in the JSON files
staticInputDF = (
  spark
    .read
    .schema(jsonSchema)
    .json(inputPath)
)

# COMMAND ----------

display(staticInputDF)

# COMMAND ----------

#Now we can compute the number of "open" and "close" actions with one hour windows. To do this, we will group by the action column and 1 hour windows over the time column.
from pyspark.sql.functions import *      # for window() function

staticCountsDF = (
  staticInputDF
    .groupBy(
       staticInputDF.action, window(staticInputDF.time, "1 hour"))    
    .count()
)
staticCountsDF.cache()

# Register the DataFrame as table 'static_counts'
staticCountsDF.createOrReplaceTempView("static_counts")

# COMMAND ----------

# MAGIC %sql select action, sum(count) as total_count from static_counts group by action

# COMMAND ----------

# MAGIC %sql select action, date_format(window.end, "MMM-dd HH:mm") as time, count from static_counts order by time, action

# COMMAND ----------

#Note the two ends of the graph. The close actions are generated such that they are after the corresponding open actions, so there are more "opens" in the beginning and more "closes" in the end.

# COMMAND ----------

#Stream Processing

#Now that we have analyzed the data interactively, let's convert this to a streaming query that continuously updates as data comes. Since we just have a static set of files, we are going to emulate a stream from them by reading one file at a time, in the chronological order they were created. The query we have to write is pretty much the same as the interactive query above.

from pyspark.sql.functions import *

# Similar to definition of staticInputDF above, just using `readStream` instead of `read`

streamingInputDF = (
  spark
    .readStream                       
    .schema(jsonSchema)               # Set the schema of the JSON data
    .option("maxFilesPerTrigger", 1)  # Treat a sequence of files as a stream by picking one file at a time
    .json(inputPath)
)

# Same query as staticInputDF
streamingCountsDF = (                 
  streamingInputDF
    .groupBy(
      streamingInputDF.action, 
      window(streamingInputDF.time, "5 minutes"))
    .count()
)

# Just to check, is this DF actually a streaming DF?
streamingCountsDF.isStreaming

# COMMAND ----------

#As you can see, streamingCountsDF is a streaming Dataframe (streamingCountsDF.isStreaming was true). You can start streaming computation, by defining the sink and starting it. In our case, we want to interactively query the counts (same queries as above), so we will set the complete set of 1 hour counts to be in a in-memory table.

spark.conf.set("spark.sql.shuffle.partitions", "2")  # keep the size of shuffles small

query = (
  streamingCountsDF
    .writeStream
    .format("memory")        # memory = store in-memory table 
    .queryName("counts")     # counts = name of the in-memory table
    .outputMode("complete")  # complete = all the counts should be in the table
    .start()
)

# COMMAND ----------

#query is a handle to the streaming query that is running in the background. This query is continuously picking up files and updating the windowed counts.

#Note the status of query in the above cell. The progress bar shows that the query is active. Furthermore, if you expand the > counts above, you will find the number of files they have already processed.

#Let's wait a bit for a few files to be processed and then interactively query the in-memory counts table.
from time import sleep
sleep(5)  # wait a bit for computation to start

# COMMAND ----------

# MAGIC %sql select action, date_format(window.end, "MMM-dd HH:mm") as time, count from counts order by time, action

# COMMAND ----------

sleep(5)  # wait a bit more for more data to be computed

# COMMAND ----------

# MAGIC %sql select action, date_format(window.end, "MMM-dd HH:mm") as time, count from counts order by time, action

# COMMAND ----------

#Also, let's see the total number of "opens" and "closes".
#%sql select action, sum(count) as total_count from counts group by action order by action

#If you keep running the above query repeatedly, you will always find that the number of "opens" is more than the number of "closes", as expected in a data stream where a "close" always appear after corresponding "open". This shows that Structured Streaming ensures prefix integrity. Read the blog posts linked below if you want to know more.

#Note that there are only a few files, so consuming all of them there will be no updates to the counts. Rerun the query if you want to interact with the streaming query again.

#Finally, you can stop the query running in the background, either by clicking on the 'Cancel' link in the cell of the query, or by executing query.stop(). Either way, when the query is stopped, the status of the corresponding cell above will automatically update to TERMINATED.
query.stop()

# COMMAND ----------

# MAGIC %scala
# MAGIC import org.apache.spark.ml.feature.{HashingTF, IDF, Tokenizer}
# MAGIC
# MAGIC val sentenceData = spark.createDataFrame(Seq(
# MAGIC   (0.0, "Hi I heard about Spark"),
# MAGIC   (0.0, "I wish Java could use case classes"),
# MAGIC   (1.0, "Logistic regression models are neat")
# MAGIC )).toDF("label", "sentence")
# MAGIC
# MAGIC val tokenizer = new Tokenizer().setInputCol("sentence").setOutputCol("words")
# MAGIC val wordsData = tokenizer.transform(sentenceData)
# MAGIC
# MAGIC val hashingTF = new HashingTF()
# MAGIC   .setInputCol("words").setOutputCol("rawFeatures").setNumFeatures(20)
# MAGIC
# MAGIC val featurizedData = hashingTF.transform(wordsData)
# MAGIC // alternatively, CountVectorizer can also be used to get term frequency vectors
# MAGIC
# MAGIC val idf = new IDF().setInputCol("rawFeatures").setOutputCol("features")
# MAGIC val idfModel = idf.fit(featurizedData)
# MAGIC
# MAGIC val rescaledData = idfModel.transform(featurizedData)
# MAGIC rescaledData.select("label", "features").show()

# COMMAND ----------

# MAGIC %scala
# MAGIC import org.apache.spark.sql.functions._
# MAGIC import org.apache.spark.sql.expressions.Window
# MAGIC
# MAGIC val df = Seq(
# MAGIC   ("2021-01-01 00:00:00", 100),
# MAGIC   ("2021-01-01 00:01:30", 150),
# MAGIC   ("2021-01-01 00:02:30", 200),
# MAGIC   ("2021-01-01 00:03:00", 50),
# MAGIC   ("2021-01-01 00:04:00", 100),
# MAGIC   ("2021-01-01 00:05:30", 150),
# MAGIC   ("2021-01-01 00:06:00", 75),
# MAGIC   ("2021-01-01 00:07:00", 125),
# MAGIC   ("2021-01-01 00:08:00", 50),
# MAGIC   ("2021-01-01 00:09:30", 200),
# MAGIC   ("2021-01-01 00:11:30", 200)
# MAGIC ).toDF("timestamp", "bytes_sent")
# MAGIC
# MAGIC val windowSpec = Window.orderBy("timestamp")
# MAGIC   .rowsBetween(-2, 2)
# MAGIC
# MAGIC val rollingSum = sum("bytes_sent").over(windowSpec)
# MAGIC
# MAGIC val result = df.select(col("timestamp"), col("bytes_sent"), rollingSum.as("rolling_sum"))
# MAGIC
# MAGIC result.show()
# MAGIC

# COMMAND ----------

# MAGIC %scala
# MAGIC import org.apache.spark.sql.expressions.Window
# MAGIC import org.apache.spark.sql.functions._
# MAGIC
# MAGIC // #create a sample dataframe
# MAGIC val df = Seq(
# MAGIC   (1, "a"),
# MAGIC   (2, "b"),
# MAGIC   (3, "c"),
# MAGIC   (4, "d"),
# MAGIC   (5, "e")
# MAGIC ).toDF("id", "value")
# MAGIC
# MAGIC // define a window specification
# MAGIC val windowSpec = Window.orderBy("id").rowsBetween(-1, 1)
# MAGIC
# MAGIC // define the window function to apply
# MAGIC val windowFunction = avg("id").over(windowSpec)
# MAGIC
# MAGIC // apply the window function to the dataframe
# MAGIC val resultDF = df.withColumn("movingAvg", windowFunction)
# MAGIC
# MAGIC resultDF.show()
# MAGIC

# COMMAND ----------

# Demonstration for range between

# COMMAND ----------

# MAGIC %scala
# MAGIC import org.apache.spark.sql.expressions.Window
# MAGIC import org.apache.spark.sql.functions._
# MAGIC
# MAGIC // create a sample dataframe
# MAGIC val df = Seq(
# MAGIC   (1, "a", 10),
# MAGIC   (2, "b", 20),
# MAGIC   (3, "c", 30),
# MAGIC   (4, "d", 40),
# MAGIC   (5, "e", 50)
# MAGIC ).toDF("id", "value", "amount")
# MAGIC
# MAGIC // define a window specification based on a range of values
# MAGIC val windowSpec = Window.orderBy("id").rangeBetween(-10, 10)
# MAGIC
# MAGIC // define the window function to apply
# MAGIC val windowFunction = sum("amount").over(windowSpec)
# MAGIC
# MAGIC // apply the window function to the dataframe
# MAGIC val resultDF = df.withColumn("runningSum", windowFunction)
# MAGIC
# MAGIC resultDF.show()
# MAGIC

# COMMAND ----------

# MAGIC %scala
# MAGIC import org.apache.spark.sql.functions._
# MAGIC import org.apache.spark.sql.expressions.Window
# MAGIC
# MAGIC val df = Seq(
# MAGIC   ("2021-01-01 09:00:00", 100.0),
# MAGIC   ("2021-01-01 09:10:00", 120.0),
# MAGIC   ("2021-01-01 09:20:00", 110.0),
# MAGIC   ("2021-01-01 09:30:00", 90.0),
# MAGIC   ("2021-01-01 09:40:00", 95.0),
# MAGIC   ("2021-01-01 09:50:00", 105.0),
# MAGIC   ("2021-01-01 10:00:00", 125.0),
# MAGIC   ("2021-01-01 10:10:00", 130.0),
# MAGIC   ("2021-01-01 10:20:00", 140.0),
# MAGIC   ("2021-01-01 10:30:00", 135.0),
# MAGIC   ("2021-01-01 10:40:00", 130.0),
# MAGIC   ("2021-01-01 10:50:00", 125.0)
# MAGIC ).toDF("timestamp", "price")
# MAGIC
# MAGIC val windowSpec = Window.orderBy("timestamp")
# MAGIC   .rangeBetween(-60 * 60, 0)
# MAGIC
# MAGIC val rollingAvg = avg("price").over(windowSpec)
# MAGIC
# MAGIC val result = df.select(col("timestamp"), col("price"), rollingAvg.as("rolling_avg"))
# MAGIC
# MAGIC result.show()
# MAGIC

# COMMAND ----------


